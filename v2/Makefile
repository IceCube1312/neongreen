CC = /home/icecube/IMpstuff/neongreen_src/cross/bin/i686-elf-gcc
AS = /home/icecube/IMpstuff/neongreen_src/cross/bin/i686-elf-as
CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra -mno-sse -mno-mmx -g
LDFLAGS = -ffreestanding -O2 -nostdlib -lgcc

all: neongreen.iso

boot.o: boot.s
	$(AS) -g boot.s -o boot.o

kernel.o: kernel.c multiboot.h
	$(CC) -c kernel.c -o kernel.o $(CFLAGS)

neongreen.bin: boot.o kernel.o linker.ld
	$(CC) -T linker.ld -o neongreen.bin $(LDFLAGS) boot.o kernel.o
	grub2-file --is-x86-multiboot neongreen.bin && echo "==> MULTIBOOT VALID!"

neongreen.iso: neongreen.bin grub.cfg
	mkdir -p isodir/boot/grub
	cp neongreen.bin isodir/boot/neongreen.bin
	cp grub.cfg isodir/boot/grub/grub.cfg
	grub2-mkrescue -o neongreen.iso isodir

qemu: neongreen.iso
	qemu-system-i386 -cdrom neongreen.iso

qemu-gdb: neongreen.iso
	qemu-system-i386 -cdrom neongreen.iso -s -S

clean:
	rm -rf *.o neongreen.bin neongreen.iso isodir

.PHONY: all qemu qemu-gdb clean
