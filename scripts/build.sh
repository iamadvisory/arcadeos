#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

if [[ "$(basename "$ROOT")" != "ArcadeOS" ]]; then
  echo "Error: project root must be ArcadeOS." >&2
  exit 1
fi

echo "=== Cleaning bootloader ==="
cd bootloader
make clean

echo "=== Building bootloader ==="
make

echo "=== Cleaning kernel ==="
cd ../kernel
make clean

echo "=== Building kernel ==="
make

cd "$ROOT"

echo "=== Preparing EFI directory ==="
mkdir -p $ROOT/esp/EFI/BOOT
mkdir -p $ROOT/esp/EFI/ArcadeOS

cp $ROOT/build/kernel.elf $ROOT/esp/EFI/ArcadeOS/kernel.elf
cp $ROOT/build/boot $ROOT/esp/EFI/BOOT/BOOTX64.EFI

echo "=== Creating EFI disk image ==="
rm -f $ROOT/build/esp.img

dd if=/dev/zero of=$ROOT/build/esp.img bs=1M count=64 status=progress
mkfs.fat -F 32 -n ARCADEOS $ROOT/build/esp.img

echo "=== Copying EFI files ==="
mmd -i $ROOT/build/esp.img ::/EFI
mmd -i $ROOT/build/esp.img ::/EFI/BOOT
mmd -i $ROOT/build/esp.img ::/EFI/ArcadeOS

mcopy -i $ROOT/build/esp.img \
    $ROOT/esp/EFI/BOOT/BOOTX64.EFI \
    ::/EFI/BOOT/

mcopy -i $ROOT/build/esp.img \
    $ROOT/esp/EFI/ArcadeOS/kernel.elf \
    ::/EFI/ArcadeOS/

echo "=== Verifying EFI image ==="
mdir -i $ROOT/build/esp.img ::/EFI/BOOT/
mdir -i $ROOT/build/esp.img ::/EFI/ArcadeOS/

echo "=== Build Completed! ==="
