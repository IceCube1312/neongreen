CC = /home/icecube/IMpstuff/neongreen_src/cross/bin/i686-elf-gcc
AS = /home/icecube/IMpstuff/neongreen_src/cross/bin/i686-elf-as
CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra
LDFLAGS = -ffreestanding -O2 -nostdlib -lgcc

all: neongreen.bin

boot.o: boot.s
	$(AS) boot.s -o boot.o

kernel.o: kernel.c
	$(CC) -c kernel.c -o kernel.o $(CFLAGS)

neongreen.bin: boot.o kernel.o linker.ld
	$(CC) -T linker.ld -o neongreen.bin $(LDFLAGS) boot.o kernel.o
	grub2-file --is-x86-multiboot neongreen.bin && echo "==> MULTIBOOT VALID!"

qemu: neongreen.bin
	qemu-system-i386 -kernel neongreen.bin

clean:
	rm -f *.o neongreen.bin

.PHONY: all qemu clean
