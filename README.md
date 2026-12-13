# ArcadeOS - modern retro-gaming
### This is an OS that *WILL* have emulators for some retro consoles (like PS1, NES, etc.).

[Site](https://iamadvisory.github.io/arcadeos/)
Contributor guidelines: [rules.md](docs/rules.md)

## Build and run with QEMU (QEMU and OVMF are required)
```bash
git clone [https://github.com/iamadvisory/arcadeos](https://github.com/iamadvisory/arcadeos)
cd arcadeos
mkdir build
./scripts/build.sh
./scripts/run.sh
```
## Build and install on USB drive (it will ERASE your USB drive)
```bash
git clone [https://github.com/iamadvisory/arcadeos](https://github.com/iamadvisory/arcadeos)
cd arcadeos
mkdir build
./scripts/build.sh
./scripts/write_on_usb.sh
```
