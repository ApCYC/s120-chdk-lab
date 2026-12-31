#!/usr/bin/env bash
set -euo pipefail

# One-command build script for Canon PowerShot S120 (1.01a) CHDK + zh-TW UTF-8 UI
# Usage:
#   ./scripts/build.sh              # Clone (if needed), patch, and build DISKBOOT.BIN + modules
#   ./scripts/build.sh --package    # Build and also create dist/s120-101a-chdk-zh_tw.zip
#   ./scripts/build.sh --no-clean   # Skip `make clean` for faster incremental rebuilds

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CHDK_DIR="$REPO_ROOT/chdk"
DO_CLEAN=1
DO_PACKAGE=0

for arg in "$@"; do
    case "$arg" in
        --no-clean) DO_CLEAN=0 ;;
        --package)  DO_PACKAGE=1 ;;
        -h|--help)
            sed -n '3,9p' "$0"
            exit 0
            ;;
        *)
            echo "Unknown option: $arg" >&2
            exit 1
            ;;
    esac
done

apply_patch_idempotent() {
    local patch_file="$1"
    local label="$2"
    if git -C "$CHDK_DIR" apply --reverse --check "$patch_file" 2>/dev/null; then
        echo "[skip] $label already applied."
    elif git -C "$CHDK_DIR" apply --check "$patch_file" 2>/dev/null; then
        git -C "$CHDK_DIR" apply "$patch_file"
        echo "[ok]   Applied $label."
    else
        echo "[err]  Failed to apply $label ($patch_file). Check upstream CHDK changes." >&2
        exit 1
    fi
}

if [[ ! -d "$CHDK_DIR/.git" ]]; then
    echo "[step] Cloning upstream CHDK trunk into $CHDK_DIR ..."
    git clone --depth 1 https://github.com/CHDK/chdk.git "$CHDK_DIR"
fi

echo "[step] Syncing S120 1.01a port files into chdk/ ..."
mkdir -p "$CHDK_DIR/loader" "$CHDK_DIR/platform"
rm -rf "$CHDK_DIR/loader/s120" "$CHDK_DIR/platform/s120"
cp -r "$REPO_ROOT/port/loader/s120" "$CHDK_DIR/loader/s120"
cp -r "$REPO_ROOT/port/platform/s120" "$CHDK_DIR/platform/s120"

echo "[step] Applying build & UTF-8 CJK UI patches ..."
apply_patch_idempotent "$REPO_ROOT/patches/chdk-s120-build.patch" "chdk-s120-build.patch (GCC/S120 build fixes)"
apply_patch_idempotent "$REPO_ROOT/scripts/zh-tw/rbf_font_utf8.patch" "rbf_font_utf8.patch (UTF-8 CJK UI)"

if [[ ! -f "$CHDK_DIR/localbuildconf.inc" ]]; then
    cp "$REPO_ROOT/patches/localbuildconf.inc.example" "$CHDK_DIR/localbuildconf.inc"
    echo "[ok]   Created chdk/localbuildconf.inc from template."
fi

echo "[step] Installing zh-TW language & bitmap font assets ..."
mkdir -p "$CHDK_DIR/CHDK/LANG" "$CHDK_DIR/CHDK/FONTS"
cp "$REPO_ROOT/scripts/zh-tw/zh_tw.lng" "$CHDK_DIR/CHDK/LANG/zh_tw.lng"
cp "$REPO_ROOT/scripts/zh-tw/zh_tw16.cjk" "$CHDK_DIR/CHDK/FONTS/zh_tw16.cjk"

echo "[step] Building CHDK for s120 1.01a (single-threaded; do NOT use -j) ..."
if [[ "$DO_CLEAN" -eq 1 ]]; then
    make -C "$CHDK_DIR" PLATFORM=s120 PLATFORMSUB=101a clean
fi
make -C "$CHDK_DIR" PLATFORM=s120 PLATFORMSUB=101a fir

echo "[done] Built:"
ls -lh "$CHDK_DIR/bin/DISKBOOT.BIN"

if [[ "$DO_PACKAGE" -eq 1 ]]; then
    python3 "$REPO_ROOT/scripts/package_release.py"
fi
