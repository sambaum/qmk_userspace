#!/bin/bash
set -e

QMK_VERSION="0.33.7"
QMK_REPO="https://github.com/qmk/qmk_firmware.git"

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
QMK_FIRMWARE_DIR="$SCRIPT_DIR/qmk_firmware"

KEYBOARDS=(
    "mt/ncr80/r2/hotswap:sambaum"
    "chaos65:sambaum"
    "owlab/link65/hotswap:sambaum"
    "kprepublic/bm68hsrgb/rev1:sambaum"
    "kprepublic/bm16a/v1:sambaum"
    "dztech/dz65rgb:sambaum"
    "novelkeys/nk65:sambaum"
)

DEST="/mnt/NetworkDrives/other/Software/Keyboard/binaries"

CYAN="\033[1;36m"
GREEN="\033[1;32m"
RED="\033[1;31m"
RESET="\033[0m"

# Ensure qmk_firmware is available at the pinned version
if [ ! -d "$QMK_FIRMWARE_DIR/.git" ]; then
    echo -e "${CYAN}==> Cloning qmk_firmware $QMK_VERSION...${RESET}"
    git clone --branch "$QMK_VERSION" --depth 1 "$QMK_REPO" "$QMK_FIRMWARE_DIR"
    git -C "$QMK_FIRMWARE_DIR" submodule update --init --recursive
else
    CURRENT=$(git -C "$QMK_FIRMWARE_DIR" describe --tags --exact-match 2>/dev/null || echo "unknown")
    if [ "$CURRENT" != "$QMK_VERSION" ]; then
        echo -e "${CYAN}==> Updating qmk_firmware to $QMK_VERSION (currently $CURRENT)...${RESET}"
        git -C "$QMK_FIRMWARE_DIR" fetch --depth 1 origin "refs/tags/$QMK_VERSION:refs/tags/$QMK_VERSION"
        git -C "$QMK_FIRMWARE_DIR" clean -fd
        git -C "$QMK_FIRMWARE_DIR" checkout "$QMK_VERSION"
        git -C "$QMK_FIRMWARE_DIR" submodule update --init --recursive
    fi
fi

export QMK_USERSPACE="$SCRIPT_DIR"

# Apply local patches to the firmware clone. Skipped if already applied.
# Remove a patch here once it's merged upstream and the QMK_VERSION is bumped past it.
for patch in "$SCRIPT_DIR/patches/"*.patch; do
    [ -f "$patch" ] || continue
    if ! git -C "$QMK_FIRMWARE_DIR" apply --check --reverse "$patch" 2>/dev/null; then
        echo -e "${CYAN}==> Applying patch: $(basename "$patch")${RESET}"
        git -C "$QMK_FIRMWARE_DIR" apply "$patch"
    fi
done

FAILED=()

for kb in "${KEYBOARDS[@]}"; do
    echo -e "${CYAN}==> Building $kb${RESET}"
    if (cd "$QMK_FIRMWARE_DIR" && util/docker_build.sh "$kb"); then
        echo -e "${GREEN}==> OK: $kb${RESET}"
        echo
    else
        echo -e "${RED}==> FAILED: $kb${RESET}"
        echo
        FAILED+=("$kb")
    fi
done

echo ""
if [ ${#FAILED[@]} -eq 0 ]; then
    echo -e "${GREEN}All builds succeeded.${RESET}"
else
    echo -e "${RED}Failed builds:${RESET}"
    for kb in "${FAILED[@]}"; do
        echo "  $kb"
    done
    exit 1
fi

echo ""
echo -e "${CYAN}==> Copying firmware to $DEST/$QMK_VERSION${RESET}"
mkdir -p "$DEST/$QMK_VERSION"
cp -- "$QMK_FIRMWARE_DIR"/*.bin "$QMK_FIRMWARE_DIR"/*.hex "$DEST/$QMK_VERSION/" 2>/dev/null || true
echo -e "${GREEN}==> Done.${RESET}"
