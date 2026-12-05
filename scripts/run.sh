#!/usr/bin/env bash
set -e

echo "=== STARTING QEMU ==="
qemu-system-x86_64   -machine q35   -m 512M   -drive if=pflash,format=raw,readonly=on,file=/usr/share/edk2/ovmf/OVMF_CODE.fd   -drive if=pflash,format=raw,file=OVMF_VARS.fd   -drive format=raw,file=build/esp.img   -boot order=c
