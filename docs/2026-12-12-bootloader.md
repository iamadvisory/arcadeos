## Bootloader
I deleted my own bootloader because it's hard to support a bootloader based on posix-uefi. Limine gives me the opportunity to write the kernel and emulators.

## Build and run
`build.sh` and `run.sh` were rewritten for the new bootloader.

## Kernel
For now, the kernel is just a simple loop.
