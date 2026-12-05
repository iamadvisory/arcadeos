#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID:-$(id -u)}" -ne 0 ]]; then
  echo "Error: run this script with sudo (or as root)." >&2
  exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

if [[ "$(basename "$ROOT")" != "ArcadeOS" ]]; then
  echo "Error: project root must be ArcadeOS." >&2
  exit 1
fi

cd "$ROOT"

read -r -p "> Enter target device (e.g. /dev/sdb): " input_device

if [[ -z "$input_device" ]]; then
  echo "Error: device path cannot be empty." >&2
  exit 1
fi

if [[ "$input_device" == ~* ]]; then
  target_device="${HOME}${input_device:1}"
else
  target_device="$input_device"
fi

if [[ ! -b "$target_device" ]]; then
  echo "Error: '$target_device' is not a block device." >&2
  exit 1
fi

if [[ "$target_device" =~ (nvme|loop|mmcblk)[0-9]+$ ]]; then
  part_device="${target_device}p1"
else
  part_device="${target_device}1"
fi

echo "=== WRITING ARCADEOS ON $target_device ==="
wipefs -a "$target_device"
parted -s "$target_device" mklabel gpt
parted -s "$target_device" mkpart ESP fat32 1MiB 100%
parted -s "$target_device" set 1 esp on

udevadm settle
mkfs.fat -F 32 -n ARCADEOS "$part_device"

mount "$part_device" /mnt
cp -r bootloader/esp/* /mnt/
umount /mnt

echo "=== COMPLETED ==="
