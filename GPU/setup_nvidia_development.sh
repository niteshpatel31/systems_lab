
    
  
#!/usr/bin/env bash
set -Eeuo pipefail

# NVIDIA RTX 3050 + C++/CUDA development setup for Arch Linux.
# Run as your normal user: ./setup_nvidia_development.sh
# Do NOT run with sudo.

readonly SCRIPT_NAME="${0##*/}"

log() {
    printf '\n[%s] %s\n' "$1" "$2"
}

fail() {
    printf '\nERROR: %s\n' "$1" >&2
    exit 1
}

on_error() {
    local exit_code=$?
    printf '\nERROR: %s failed at line %s (exit code %s).\n' \
        "$SCRIPT_NAME" "${BASH_LINENO[0]:-unknown}" "$exit_code" >&2
    exit "$exit_code"
}
trap on_error ERR

printf '=== NVIDIA RTX 3050 C++ / CUDA Development Setup ===\n'

# yay/makepkg must never be run as root. This script uses pacman for
# repository packages only, so it does not invoke AUR builds.
if [[ "$EUID" -eq 0 ]]; then
    fail "Run this script as your regular user, without sudo. Example: ./$SCRIPT_NAME"
fi

command -v pacman >/dev/null 2>&1 || fail "pacman was not found. This script is intended for Arch Linux."
command -v sudo >/dev/null 2>&1 || fail "sudo was not found. Install and configure sudo first."

log "1/4" "Checking installed kernels and matching headers..."

mapfile -t KERNELS < <(
    pacman -Qq | grep -E '^(linux|linux-lts|linux-zen|linux-hardened)$' || true
)

if (( ${#KERNELS[@]} == 0 )); then
    printf 'No standard Arch kernel package was detected. Running kernel: %s\n' "$(uname -r)" >&2
    fail "Cannot safely choose kernel headers. For a custom kernel, install its matching headers manually and adapt this script."
fi

HEADERS=()
for kernel in "${KERNELS[@]}"; do
    HEADERS+=("${kernel}-headers")
done

printf 'Detected kernel packages: %s\n' "${KERNELS[*]}"
printf 'Matching header packages: %s\n' "${HEADERS[*]}"

log "2/4" "Refreshing package databases and upgrading repository packages..."
sudo -v

# Deliberately do not use `yay` or `cuda-tools` here:
# - yay is unnecessary because all requested packages are in official repos.
# - cuda-tools can select an unrelated AUR provider (for example cuda-pascal-tools).
# - no clang/clangd package is requested, preserving an existing clangd-bin install.

log "3/4" "Installing NVIDIA driver, CUDA toolkit, and C++ build tools..."
PACKAGES=(
    base-devel
    dkms
    "${HEADERS[@]}"
    nvidia-open-dkms
    nvidia-utils
    nvidia-settings
    cuda
    cmake
    ninja
    gdb
)

sudo pacman -Syu --needed "${PACKAGES[@]}"

log "4/4" "Installation transaction completed."

cat <<'INFO'

No bootloader, mkinitcpio, shell startup, or kernel-command-line files were
changed. Current Arch NVIDIA packages enable DRM modesetting by default.
The CUDA package supplies its own environment configuration; no manual
.bashrc/.zshrc edits are needed.

Next steps:
  1. Reboot: sudo reboot
  2. Check the NVIDIA driver: nvidia-smi
  3. Check CUDA: nvcc --version
  4. Check DRM modesetting:
       cat /sys/module/nvidia_drm/parameters/modeset
     Expected output: Y
  5. Check DKMS module status:
       dkms status

If nvidia-smi or nvcc is not found immediately after installation, reboot
and log in again before troubleshooting.
INFO
