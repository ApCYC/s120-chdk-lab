#!/usr/bin/env python3
"""
Build compact 1bpp 16x16 CJK bitmap font (zh_tw16.cjk) for CHDK rbf_font.c
from scripts/zh-tw/zh_tw.lng, and validate zh_tw.lng against english.lng.

Binary format (little-endian):
  struct cjk_font_hdr {
      uint32_t magic;       // 0x314B4A43 ("CJK1")
      uint16_t count;       // number of glyphs (sorted ascending by codepoint)
      uint8_t  width;       // 16
      uint8_t  height;      // 16
      uint16_t stride;      // 2 ((width + 7) // 8)
      uint16_t glyph_size;  // 32 (stride * height)
  };                        // 12 bytes
  uint16_t codepoints[count];
  uint8_t  glyphs[count * glyph_size]; // 1bpp row-major, LSB-first per byte
"""

import argparse
import os
import re
import shutil
import struct
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

CJK_FONT_MAGIC = 0x314B4A43  # "CJK1"
DEFAULT_FONT_CANDIDATES = [
    "/usr/share/fonts/adobe-source-han-sans/SourceHanSansTW-Regular.otf",
    "/usr/share/fonts/adobe-source-han-sans/SourceHanSansTW-Medium.otf",
    "/usr/share/fonts/wenquanyi/wqy-zenhei/wqy-zenhei.ttc",
    "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
]

LINE_RE = re.compile(r'^\s*(\d+)\s+"((?:[^"\\]|\\.)*)"')
FMT_RE = re.compile(r'%[-+0 #]*\d*(?:\.\d+)?[diuoxXfFeEgGaAcspn%]')


def parse_lng(path: Path, encoding: str = "utf-8") -> dict[int, str]:
    entries: dict[int, str] = {}
    raw = path.read_bytes().decode(encoding)
    for lineno, line in enumerate(raw.splitlines(), 1):
        m = LINE_RE.match(line)
        if m:
            lang_id = int(m.group(1))
            text = m.group(2)
            entries[lang_id] = text
    return entries


def extract_fmt_specs(text: str) -> list[str]:
    return [m for m in FMT_RE.findall(text) if m != "%%"]


def validate_lng(zh_entries: dict[int, str], en_path: Path) -> None:
    # 1. Check total langbufneed against CHDK lang.c 15-bit offset limit (32766 bytes)
    langbufneed = sum(len(s.encode("utf-8")) + 1 for s in zh_entries.values())
    print(f"[validate] zh_tw.lng entries: {len(zh_entries)}, langbufneed: {langbufneed} / 32766 bytes")
    if langbufneed >= 32000:
        raise RuntimeError(f"langbufneed ({langbufneed}) approaches 32766-byte limit in lang.c!")

    # 2. Check UTF-8 byte lengths (must be 1-byte ASCII or 3-byte BMP)
    bad_chars = []
    for lang_id, text in zh_entries.items():
        for ch in text:
            cp = ord(ch)
            if cp >= 0x80 and not (0x0800 <= cp <= 0xFFFF):
                bad_chars.append((lang_id, ch, hex(cp)))
    if bad_chars:
        raise RuntimeError(f"Non-3-byte UTF-8 chars found (incompatible with 3-byte decoder): {bad_chars[:10]}")

    # 3. Compare against english.lng if present
    if en_path.exists():
        en_entries = parse_lng(en_path, encoding="latin1")
        missing = sorted(set(en_entries) - set(zh_entries))
        extra = sorted(set(zh_entries) - set(en_entries))
        if missing:
            raise RuntimeError(f"Missing lang IDs compared to english.lng: {missing[:20]}")
        if extra:
            print(f"[validate] WARNING: extra lang IDs not in english.lng: {extra}")

        fmt_mismatches = []
        for lang_id, en_text in en_entries.items():
            zh_text = zh_entries[lang_id]
            en_fmts = extract_fmt_specs(en_text)
            zh_fmts = extract_fmt_specs(zh_text)
            if en_fmts != zh_fmts:
                fmt_mismatches.append((lang_id, en_fmts, zh_fmts))
        if fmt_mismatches:
            raise RuntimeError(f"Format specifier mismatches: {fmt_mismatches[:10]}")
        print(f"[validate] All {len(en_entries)} IDs and printf format specifiers match english.lng!")


def pick_font_path(user_font: str | None) -> str:
    if user_font:
        if not os.path.exists(user_font):
            raise FileNotFoundError(f"Font not found: {user_font}")
        return user_font
    for cand in DEFAULT_FONT_CANDIDATES:
        if os.path.exists(cand):
            return cand
    raise FileNotFoundError("No Traditional Chinese system font found. Pass --font /path/to/font.otf")


def rasterize_glyph(ch: str, font: ImageFont.FreeTypeFont, width: int, height: int, threshold: int) -> bytes:
    """Rasterize a single CJK character into 1bpp LSB-first bitmap (width x height)."""
    # Render onto a slightly larger grayscale canvas to measure ink bbox cleanly
    pad = 4
    canvas_w = width + pad * 2
    canvas_h = height + pad * 2
    img = Image.new("L", (canvas_w, canvas_h), 0)
    draw = ImageDraw.Draw(img)

    # Use anchor="lt" at (pad, pad) and center the actual ink bounding box within (width x height)
    draw.text((pad, pad), ch, fill=255, font=font)
    bbox = img.getbbox()

    out = Image.new("L", (width, height), 0)
    if bbox:
        crop = img.crop(bbox)
        cw, ch_h = crop.size
        # If slightly larger than target box, resize down cleanly
        if cw > width or ch_h > height:
            scale = min(width / cw, height / ch_h)
            nw = max(1, int(round(cw * scale)))
            nh = max(1, int(round(ch_h * scale)))
            crop = crop.resize((nw, nh), Image.Resampling.LANCZOS)
            cw, ch_h = crop.size
        ox = (width - cw) // 2
        oy = (height - ch_h) // 2
        out.paste(crop, (ox, oy))

    stride = (width + 7) // 8
    buf = bytearray(stride * height)
    px = out.load()
    for y in range(height):
        for x in range(width):
            if px[x, y] >= threshold:
                buf[y * stride + (x >> 3)] |= (1 << (x & 7))
    return bytes(buf)


def preview_glyph(ch: str, glyph: bytes, width: int, height: int) -> str:
    stride = (width + 7) // 8
    lines = [f"--- U+{ord(ch):04X} '{ch}' ---"]
    for y in range(height):
        row = ""
        for x in range(width):
            bit = glyph[y * stride + (x >> 3)] & (1 << (x & 7))
            row += "##" if bit else ".."
        lines.append(row)
    return "\n".join(lines)


def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description="Build compact CHDK CJK 1bpp font from zh_tw.lng")
    parser.add_argument("--lng", type=Path, default=repo_root / "scripts/zh-tw/zh_tw.lng")
    parser.add_argument("--en-lng", type=Path, default=repo_root / "chdk/CHDK/LANG/english.lng")
    parser.add_argument("--out", type=Path, default=repo_root / "chdk/CHDK/FONTS/zh_tw16.cjk")
    parser.add_argument("--mirror-out", type=Path, default=repo_root / "scripts/zh-tw/zh_tw16.cjk")
    parser.add_argument("--chdk-lng", type=Path, default=repo_root / "chdk/CHDK/LANG/zh_tw.lng")
    parser.add_argument("--font", type=str, default=None)
    parser.add_argument("--size", type=int, default=15, help="FreeType pixel size inside 16x16 cell")
    parser.add_argument("--width", type=int, default=16)
    parser.add_argument("--height", type=int, default=16)
    parser.add_argument("--threshold", type=int, default=108, help="Grayscale binarization threshold (0-255)")
    parser.add_argument("--preview", type=str, default="", help="Optional string of chars to ASCII-preview")
    args = parser.parse_args()

    zh_entries = parse_lng(args.lng, encoding="utf-8")
    validate_lng(zh_entries, args.en_lng)

    # Collect unique non-ASCII BMP codepoints
    codepoints = sorted({ord(ch) for text in zh_entries.values() for ch in text if ord(ch) >= 0x80})
    print(f"[build] Unique non-ASCII glyphs: {len(codepoints)}")

    font_path = pick_font_path(args.font)
    print(f"[build] Using font: {font_path} (size={args.size}px, cell={args.width}x{args.height}, thresh={args.threshold})")
    font = ImageFont.truetype(font_path, args.size)

    stride = (args.width + 7) // 8
    glyph_size = stride * args.height

    glyph_blobs: list[bytes] = []
    glyph_map: dict[int, bytes] = {}
    for cp in codepoints:
        g = rasterize_glyph(chr(cp), font, args.width, args.height, args.threshold)
        glyph_blobs.append(g)
        glyph_map[cp] = g

    hdr = struct.pack(
        "<IHBBHH",
        CJK_FONT_MAGIC,
        len(codepoints),
        args.width,
        args.height,
        stride,
        glyph_size,
    )
    cp_table = struct.pack(f"<{len(codepoints)}H", *codepoints)
    payload = hdr + cp_table + b"".join(glyph_blobs)

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(payload)
    if args.mirror_out:
        args.mirror_out.parent.mkdir(parents=True, exist_ok=True)
        args.mirror_out.write_bytes(payload)
    if args.chdk_lng and args.chdk_lng.resolve() != args.lng.resolve():
        args.chdk_lng.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(args.lng, args.chdk_lng)

    print(f"[build] Wrote {args.out} ({len(payload)} bytes, {len(payload)/1024:.1f} KB)")
    if args.mirror_out:
        print(f"[build] Mirrored {args.mirror_out}")
    if args.chdk_lng:
        print(f"[build] Synced {args.chdk_lng}")

    # Check pixel widths of menu strings (16px/CJK + 8px/ASCII)
    widest = sorted(
        (
            (sum(args.width if ord(c) >= 0x80 else 8 for c in s), lid, s)
            for lid, s in zh_entries.items()
            if "\n" not in s and any(ord(c) >= 0x80 for c in s)
        ),
        reverse=True,
    )
    print("[build] Top 5 widest translated strings (px at 16px CJK / 8px ASCII):")
    for px_w, lid, s in widest[:5]:
        print(f"  ID {lid:3d}: {px_w:3d}px  {s}")

    if args.preview:
        for ch in args.preview:
            cp = ord(ch)
            if cp in glyph_map:
                print(preview_glyph(ch, glyph_map[cp], args.width, args.height))

    return 0


if __name__ == "__main__":
    sys.exit(main())
