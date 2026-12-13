CC = clang
AS = nasm
LD = ld.lld

CFLAGS = --target=x86_64-elf \
         -ffreestanding \
         -fno-stack-protector \
         -fno-pic \
         -mno-red-zone \
         -mcmodel=small \
         -Wall -Wextra \
		 -I../third_party/Flanterm/src \
		 -I../third_party/Flanterm/src/flanterm_backends/ -I../third_party/limine-protocol/include/

ASFLAGS = -f elf64
LDFLAGS = -nostdlib -static -T linker.ld

all: ../build/kernel.elf

../build/assets.o: assets.s
	$(AS) $(ASFLAGS) assets.s -o ../build/assets.o

../build/kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o ../build/kernel.o

../build/flanterm.o: ../third_party/Flanterm/src/flanterm.c
	$(CC) $(CFLAGS) -c ../third_party/Flanterm/src/flanterm.c -o ../build/flanterm.o

../build/flanterm/fb.o: ../third_party/Flanterm/src/flanterm_backends/fb.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c ../third_party/Flanterm/src/flanterm_backends/fb.c -o ../build/flanterm/fb.o

../build/mem.o: ../mm/mem.c
	$(CC) $(CFLAGS) -c ../mm/mem.c -o ../build/mem.o

../build/kprint.o: ../kernel/kprint.c
	$(CC) $(CFLAGS) -c ../kernel/kprint.c -o ../build/kprint.o

../build/kernel.elf: ../build/kernel.o ../build/assets.o ../build/flanterm.o ../build/flanterm/fb.o ../build/mem.o ../build/kprint.o linker.ld
	$(LD) $(LDFLAGS) ../build/kernel.o ../build/assets.o ../build/flanterm.o ../build/flanterm/fb.o ../build/mem.o ../build/kprint.o -o ../build/kernel.elf

clean:
	rm -f ../build/kernel.o ../build/assets.o ../build/flanterm.o ../build/flanterm/fb.o ../build/mem.o ../build/kprint.o ../build/kernel.elf

.PHONY: all clean
