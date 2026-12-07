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

# Keychron fork (separate tree: own ChibiOS forks, branch 2025q3, no tags -> pin a SHA)
KEYCHRON_REPO="https://github.com/Keychron/qmk_firmware.git"
KC_FORK_REF="57e682caa0a821e6de1b589e6f983f266151ab02"
KEYCHRON_DIR="$SCRIPT_DIR/qmk_firmware_keychron"
KEYCHRON_KEYBOARDS=(
    "keychron/k2_he/iso:sambaum"
    "keychron/k3_version_3/iso/rgb:sambaum"
)

DEST="/mnt/NetworkDrives/other/Software/Keyboard/binaries"

CYAN="\033[1;36m"
GREEN="\033[1;32m"
RED="\033[1;31m"
RESET="\033[0m"

# Clone/pin a firmware tree: sync_tree <dir> <repo> <ref>
sync_tree() {
    local dir="$1" repo="$2" ref="$3"
    if [ ! -d "$dir/.git" ]; then
        echo -e "${CYAN}==> Cloning $repo @ $ref...${RESET}"
        git init -q "$dir"
        git -C "$dir" remote add origin "$repo"
        git -C "$dir" fetch --depth 1 origin "$ref"
        git -C "$dir" checkout -q FETCH_HEAD
        git -C "$dir" submodule update --init --recursive
    else
        local current
        current=$(git -C "$dir" rev-parse HEAD)
        # Tags: compare peeled commit; SHAs: compare directly
        local want
        want=$(git -C "$dir" rev-parse -q --verify "$ref^{commit}" 2>/dev/null || echo "")
        if [ "$want" != "$current" ]; then
            echo -e "${CYAN}==> Updating $dir to $ref (currently ${current:0:12})...${RESET}"
            git -C "$dir" fetch --depth 1 origin "$ref"
            git -C "$dir" clean -fd
            git -C "$dir" checkout -q FETCH_HEAD
            git -C "$dir" submodule update --init --recursive
        fi
    fi
}

sync_tree "$QMK_FIRMWARE_DIR" "$QMK_REPO" "refs/tags/$QMK_VERSION"
sync_tree "$KEYCHRON_DIR" "$KEYCHRON_REPO" "$KC_FORK_REF"

export QMK_USERSPACE="$SCRIPT_DIR"

# Apply local patches to a firmware clone. Skipped if already applied.
# patches/qmk/ is for the upstream tree, patches/keychron/ for the Keychron fork.
# Remove a patch once it's merged upstream and the pinned version is bumped past it.
apply_patches() {
    local dir="$1" patchdir="$2"
    for patch in "$patchdir"/*.patch; do
        [ -f "$patch" ] || continue
        if ! git -C "$dir" apply --check --reverse "$patch" 2>/dev/null; then
            echo -e "${CYAN}==> Applying patch to $(basename "$dir"): $(basename "$patch")${RESET}"
            git -C "$dir" apply "$patch"
        fi
    done
}

apply_patches "$QMK_FIRMWARE_DIR" "$SCRIPT_DIR/patches/qmk"
apply_patches "$KEYCHRON_DIR" "$SCRIPT_DIR/patches/keychron"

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

for kb in "${KEYCHRON_KEYBOARDS[@]}"; do
    echo -e "${CYAN}==> Building (keychron fork) $kb${RESET}"
    if (cd "$KEYCHRON_DIR" && util/docker_build.sh "$kb"); then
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

KC_DEST="$DEST/keychron-${KC_FORK_REF:0:8}"
echo -e "${CYAN}==> Copying keychron firmware to $KC_DEST${RESET}"
mkdir -p "$KC_DEST"
cp -- "$KEYCHRON_DIR"/*.bin "$KEYCHRON_DIR"/*.hex "$KC_DEST/" 2>/dev/null || true
echo -e "${GREEN}==> Done.${RESET}"
