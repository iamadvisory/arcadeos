#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

if [[ "$(basename "$ROOT")" != "arcadeos" ]]; then
  echo "Error: project root must be arcadeos." >&2
  exit 1
fi

LIMINE_DIR="$ROOT/third_party/limine-12.11.3"
BOOTX64="$LIMINE_DIR/bin/BOOTX64.EFI"
KERNEL_ELF="$ROOT/build/kernel.elf"
ESP_IMG="$ROOT/build/esp.img"

if [[ ! -f "$BOOTX64" ]]; then
  echo "=== Building bootloader ==="
  (
  cd "$LIMINE_DIR"
  if [[ ! -x "./configure" ]]; then
    ./bootstrap
  fi
  ./configure --enable-uefi-x86-64
  make -j"$(nproc)"
)
fi

echo "=== Building kernel ==="
(
  cd "$ROOT/kernel"
  make clean
  make -j"$(nproc)"
)

echo "=== Preparing EFI directory ==="
mkdir -p "$ROOT/build" "$ROOT/esp/EFI/BOOT" "$ROOT/esp/EFI/ArcadeOS"

cp "$KERNEL_ELF" "$ROOT/esp/EFI/ArcadeOS/kernel.elf"
cp "$BOOTX64" "$ROOT/esp/EFI/BOOT/BOOTX64.EFI"

echo "=== Creating EFI disk image ==="
rm -f "$ESP_IMG"

dd if=/dev/zero of="$ESP_IMG" bs=1M count=64 status=progress
mkfs.fat -F 32 -n ARCADEOS "$ESP_IMG"

echo "=== Copying EFI files ==="
mmd -i "$ESP_IMG" ::/EFI
mmd -i "$ESP_IMG" ::/EFI/BOOT
mmd -i "$ESP_IMG" ::/EFI/ArcadeOS

mcopy -i "$ESP_IMG" "$ROOT/esp/EFI/BOOT/BOOTX64.EFI" ::/EFI/BOOT/
mcopy -i "$ESP_IMG" "$ROOT/esp/EFI/ArcadeOS/kernel.elf" ::/EFI/ArcadeOS/

if [[ -f "$ROOT/esp/limine.conf" ]]; then
  mcopy -i "$ESP_IMG" "$ROOT/esp/limine.conf" ::/
fi

echo "=== Verifying EFI image ==="
mdir -i "$ESP_IMG" ::/
mdir -i "$ESP_IMG" ::/EFI/BOOT/
mdir -i "$ESP_IMG" ::/EFI/ArcadeOS/

echo "=== Build Completed! ==="
