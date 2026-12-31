#!/usr/bin/env python3
"""Safe Linux helper to inspect and mark a FAT16/FAT32 SD partition for Canon Basic.

Writes the 6-byte ASCII signature "SCRIPT" at offset 0x1F0 (496) of the
partition Volume Boot Record (VBR), with strict safety checks to prevent
modifying mounted filesystems, MBRs, exFAT volumes, or non-SD disks.
"""

from __future__ import annotations

import argparse
import os
import re
import stat
import struct
import sys
from pathlib import Path

SCRIPT_OFFSET = 0x1F0  # 496 (FAT16 & FAT32)
SCRIPT_MAGIC = b"SCRIPT"
BOOTDISK_MAGIC = b"BOOTDISK"
BOOTDISK_OFFSET_FAT32 = 0x1E0  # 480
BOOTDISK_OFFSET_FAT16 = 0x040  # 64
BOOT_SIG_OFFSET = 0x1FE
BOOT_SIG = b"\x55\xaa"


def detect_sector_kind(sector: bytes) -> tuple[str, str]:
    """Return (kind, detail) where kind is FAT32, FAT16, EXFAT, MBR, or UNKNOWN."""
    if len(sector) < 512:
        return "UNKNOWN", f"sector too short ({len(sector)} bytes)"

    has_sig = sector[BOOT_SIG_OFFSET : BOOT_SIG_OFFSET + 2] == BOOT_SIG
    if not has_sig:
        return "UNKNOWN", "missing 0x55AA boot signature"

    if sector[3:11] == b"EXFAT   ":
        return "EXFAT", "exFAT filesystem (not supported for Canon Basic; use FAT32 <= 32GB)"

    bytes_per_sector = struct.unpack_from("<H", sector, 0x0B)[0]
    jump_ok = sector[0] in (0xEB, 0xE9)

    fat32_label = sector[0x52:0x5A]
    fat16_label = sector[0x36:0x3E]

    if jump_ok and bytes_per_sector == 512:
        if fat32_label.startswith(b"FAT32"):
            oem = sector[3:11].decode("ascii", errors="replace").strip()
            return "FAT32", f"FAT32 VBR (OEM='{oem}', bps=512)"
        if fat16_label.startswith((b"FAT16", b"FAT12", b"FAT  ")):
            oem = sector[3:11].decode("ascii", errors="replace").strip()
            fs = fat16_label.decode("ascii", errors="replace").strip()
            return "FAT16", f"{fs} VBR (OEM='{oem}', bps=512)"

    # Check if this looks like an MBR partition table (entries at 0x1BE..0x1FD)
    non_zero_parts = 0
    for idx in range(4):
        entry = sector[0x1BE + idx * 16 : 0x1BE + (idx + 1) * 16]
        ptype = entry[4]
        sectors = struct.unpack_from("<I", entry, 12)[0]
        if ptype != 0 and sectors > 0:
            non_zero_parts += 1
    if non_zero_parts > 0:
        return (
            "MBR",
            f"Master Boot Record with {non_zero_parts} partition(s); pass the partition device (e.g. /dev/sdX1 or /dev/mmcblk0p1), NOT the whole disk",
        )

    return "UNKNOWN", "unrecognized boot sector"


def get_mounted_sources() -> dict[str, str]:
    """Return mapping of resolved device paths to mountpoints from /proc/mounts."""
    mounted: dict[str, str] = {}
    try:
        with open("/proc/mounts", "r", encoding="utf-8") as fh:
            for line in fh:
                parts = line.split()
                if len(parts) >= 2 and parts[0].startswith("/dev/"):
                    real = os.path.realpath(parts[0])
                    mounted[real] = parts[1]
    except OSError:
        pass
    return mounted


def find_parent_block_name(dev_real: str) -> str | None:
    """Resolve /dev/sdb1 -> sdb, /dev/mmcblk0p1 -> mmcblk0."""
    name = os.path.basename(dev_real)
    sys_class = Path("/sys/class/block") / name
    if not sys_class.exists():
        return None
    # If this is a partition, sysfs parent directory is the whole disk.
    resolved = sys_class.resolve()
    parent_name = resolved.parent.name
    if (Path("/sys/block") / parent_name).exists():
        return parent_name
    if (Path("/sys/block") / name).exists():
        return name
    # Fallback regex
    m = re.match(r"^(mmcblk\d+)p\d+$", name)
    if m:
        return m.group(1)
    m = re.match(r"^(sd[a-z]+)\d+$", name)
    if m:
        return m.group(1)
    return name


def check_removable_sd(dev_path: str) -> tuple[bool, str]:
    """Check if target is a regular image file, removable disk, or SD/MMC card."""
    st = os.stat(dev_path)
    if stat.S_ISREG(st.st_mode):
        return True, "regular image file"
    if not stat.S_ISBLK(st.st_mode):
        return False, "not a block device or regular file"

    dev_real = os.path.realpath(dev_path)
    parent = find_parent_block_name(dev_real)
    if not parent:
        return False, "unable to determine parent block device in /sys/block"

    sys_blk = Path("/sys/block") / parent
    size_sectors = None
    try:
        size_sectors = int((sys_blk / "size").read_text().strip())
    except OSError:
        pass
    size_gb = f"{(size_sectors * 512) / (1024 ** 3):.2f} GiB" if size_sectors else "unknown size"

    removable = ""
    try:
        removable = (sys_blk / "removable").read_text().strip()
    except OSError:
        pass

    mmc_type = ""
    try:
        mmc_type = (sys_blk / "device" / "type").read_text().strip()
    except OSError:
        pass

    model = ""
    for candidate in (sys_blk / "device" / "model", sys_blk / "device" / "name"):
        try:
            model = candidate.read_text().strip()
            if model:
                break
        except OSError:
            pass

    info = f"parent={parent}, model='{model or 'unknown'}', size={size_gb}, removable={removable or '?'}, mmc_type={mmc_type or 'n/a'}"
    if removable == "1" or mmc_type in ("SD", "MMC"):
        return True, info
    return False, info


def format_hex_ascii(data: bytes) -> str:
    hex_str = " ".join(f"{b:02X}" for b in data)
    ascii_str = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    return f"{hex_str}  |{ascii_str}|"


def cmd_inspect(dev: str) -> int:
    try:
        with open(dev, "rb") as fh:
            sector = fh.read(512)
    except PermissionError:
        print(f"Error: permission denied reading {dev}. Retry with sudo.", file=sys.stderr)
        return 1
    except OSError as exc:
        print(f"Error reading {dev}: {exc}", file=sys.stderr)
        return 1

    kind, detail = detect_sector_kind(sector)
    ok_media, media_info = check_removable_sd(dev)
    mounted = get_mounted_sources()
    dev_real = os.path.realpath(dev)
    mountpoint = mounted.get(dev_real)

    cur_script = sector[SCRIPT_OFFSET : SCRIPT_OFFSET + len(SCRIPT_MAGIC)]
    cur_boot_fat32 = sector[0x1E0:0x1E8]
    cur_boot_fat16 = sector[0x40:0x48]

    print(f"Target       : {dev} (real: {dev_real})")
    print(f"Media        : {media_info} [{'OK' if ok_media else 'NON-REMOVABLE WARNING'}]")
    print(f"Mounted      : {mountpoint if mountpoint else 'no'}")
    print(f"Boot Sector  : {kind} — {detail}")
    print(f"Offset 0x1F0 : {format_hex_ascii(cur_script)}  (Canon Basic SCRIPT: {'SET' if cur_script == SCRIPT_MAGIC else 'not set'})")
    if kind == "FAT32":
        print(
            f"Offset 0x1E0 : {format_hex_ascii(cur_boot_fat32)}  "
            f"(CHDK FAT32 BOOTDISK: {'SET' if cur_boot_fat32 == BOOTDISK_MAGIC else 'not set'})"
        )
    elif kind == "FAT16":
        print(
            f"Offset 0x040 : {format_hex_ascii(cur_boot_fat16)}  "
            f"(CHDK FAT16 BOOTDISK: {'SET' if cur_boot_fat16 == BOOTDISK_MAGIC else 'not set'})"
        )

    return 0


def cmd_write(
    dev: str,
    target_kind: str,
    payload: bytes,
    action_name: str,
    assume_yes: bool,
    allow_non_removable: bool,
) -> int:
    dev_real = os.path.realpath(dev)
    mounted = get_mounted_sources()
    if dev_real in mounted:
        print(
            f"Refusing to modify {dev}: partition is currently mounted at {mounted[dev_real]}.\n"
            f"Please unmount first (e.g. `sudo umount {dev}`) and retry.",
            file=sys.stderr,
        )
        return 1

    ok_media, media_info = check_removable_sd(dev)
    if not ok_media and not allow_non_removable:
        print(
            f"Refusing to modify {dev}: device does not look like a removable/SD drive ({media_info}).\n"
            f"Double-check with `lsblk -f` before proceeding.",
            file=sys.stderr,
        )
        return 1

    try:
        with open(dev, "rb") as fh:
            sector = fh.read(512)
    except PermissionError:
        print(f"Error: permission denied accessing {dev}. Retry with sudo.", file=sys.stderr)
        return 1
    except OSError as exc:
        print(f"Error reading {dev}: {exc}", file=sys.stderr)
        return 1

    kind, detail = detect_sector_kind(sector)
    if kind not in ("FAT16", "FAT32"):
        print(f"Refusing to modify {dev}: boot sector is {kind} ({detail}).", file=sys.stderr)
        return 1

    if target_kind == "script":
        offset = SCRIPT_OFFSET
    elif target_kind == "bootdisk":
        offset = BOOTDISK_OFFSET_FAT32 if kind == "FAT32" else BOOTDISK_OFFSET_FAT16
    else:
        print(f"Unknown target kind: {target_kind}", file=sys.stderr)
        return 1

    cur = sector[offset : offset + len(payload)]
    print(f"Target        : {dev} ({media_info})")
    print(f"Boot Sector   : {kind} — {detail}")
    print(f"Current 0x{offset:03X} : {format_hex_ascii(cur)}")
    print(f"New     0x{offset:03X} : {format_hex_ascii(payload)}")

    if cur == payload:
        print(f"Already in desired state ({action_name}); nothing to write.")
        return 0

    if not assume_yes:
        reply = input(f"Type YES to {action_name} {dev} at offset 0x{offset:03X}: ").strip()
        if reply != "YES":
            print("Aborted.")
            return 1

    try:
        with open(dev, "r+b", buffering=0) as fh:
            fh.seek(offset)
            written = fh.write(payload)
            fh.flush()
            os.fsync(fh.fileno())
            if written != len(payload):
                raise OSError(f"short write: {written}/{len(payload)} bytes")
            fh.seek(offset)
            verify = fh.read(len(payload))
    except PermissionError:
        print(f"Error: permission denied writing {dev}. Retry with sudo.", file=sys.stderr)
        return 1
    except OSError as exc:
        print(f"Error writing {dev}: {exc}", file=sys.stderr)
        return 1

    if verify != payload:
        print(f"Verification FAILED! Read back: {format_hex_ascii(verify)}", file=sys.stderr)
        return 1

    print(f"Success! Verified offset 0x{offset:03X}: {format_hex_ascii(verify)}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Safely inspect or mark a FAT16/FAT32 SD partition for Canon Basic (SCRIPT) or CHDK (BOOTDISK)."
    )
    sub = parser.add_subparsers(dest="cmd", required=True)

    p_inspect = sub.add_parser("inspect", help="Inspect boot sector, SCRIPT, and BOOTDISK markers (read-only)")
    p_inspect.add_argument("device", help="Partition device (e.g. /dev/sdb1, /dev/mmcblk0p1) or image file")

    for cmd_name, help_text in (
        ("mark", "Write 'SCRIPT' at offset 0x1F0 (Canon Basic)"),
        ("clear", "Clear offset 0x1F0 (write 6 zero bytes)"),
        ("mark-boot", "Write 'BOOTDISK' at offset 0x1E0 (FAT32) or 0x040 (FAT16) for CHDK"),
        ("clear-boot", "Clear BOOTDISK marker (write 8 zero bytes)"),
    ):
        p = sub.add_parser(cmd_name, help=help_text)
        p.add_argument("device", help="Partition device (e.g. /dev/sdb1, /dev/mmcblk0p1) or image file")
        p.add_argument("--yes", action="store_true", help="Skip interactive confirmation prompt")
        p.add_argument("--allow-non-removable", action="store_true", help=argparse.SUPPRESS)

    args = parser.parse_args()
    if args.cmd == "inspect":
        return cmd_inspect(args.device)
    if args.cmd == "mark":
        return cmd_write(args.device, "script", SCRIPT_MAGIC, "mark SCRIPT on", args.yes, args.allow_non_removable)
    if args.cmd == "clear":
        return cmd_write(args.device, "script", b"\x00" * len(SCRIPT_MAGIC), "clear SCRIPT on", args.yes, args.allow_non_removable)
    if args.cmd == "mark-boot":
        return cmd_write(args.device, "bootdisk", BOOTDISK_MAGIC, "mark BOOTDISK on", args.yes, args.allow_non_removable)
    if args.cmd == "clear-boot":
        return cmd_write(args.device, "bootdisk", b"\x00" * len(BOOTDISK_MAGIC), "clear BOOTDISK on", args.yes, args.allow_non_removable)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
