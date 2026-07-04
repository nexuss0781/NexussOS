CC = gcc
AS = nasm
LD = ld

CFLAGS = -m32 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -fno-builtin -nostdinc -Iinclude
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T src/linker.ld

OBJS = src/multiboot_header.o src/boot.o src/kernel.o

all: kernel.bin iso

src/%.o: src/%.asm
	$(AS) $(ASFLAGS) $< -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

kernel.bin: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

iso: kernel.bin
	cp kernel.bin iso/boot/kernel.bin
	grub-mkrescue -o nexussos.iso iso

clean:
	rm -f $(OBJS) kernel.bin nexussos.iso
