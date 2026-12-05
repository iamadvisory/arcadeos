CC = clang
AS = nasm
LD = ld.lld

CFLAGS = --target=x86_64-elf \
         -ffreestanding \
         -fno-stack-protector \
         -fno-pic \
         -mno-red-zone \
         -mcmodel=small \
         -Wall -Wextra

ASFLAGS = -f elf64
LDFLAGS = -nostdlib -static -T linker.ld

all: ../build/kernel.elf

../build/logo.o: logo.s
	$(AS) $(ASFLAGS) logo.s -o ../build/logo.o

../build/kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o ../build/kernel.o

../build/fb.o: ../libs/fb.c
	$(CC) $(CFLAGS) -c ../libs/fb.c -o ../build/fb.o

../build/kernel.elf: ../build/kernel.o ../build/logo.o ../build/fb.o linker.ld
	$(LD) $(LDFLAGS) ../build/kernel.o ../build/logo.o ../build/fb.o -o ../build/kernel.elf

clean:
	rm -f ../build/kernel.o ../build/logo.o ../build/fb.o kernel.elf

.PHONY: all clean
