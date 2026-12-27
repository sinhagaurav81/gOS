
#!/bin/bash

set -e

echo "================================"
echo "Building MyOS v0.2"
echo "================================"

# Compile assembly entry point
nasm -f elf32 boot/boot.asm -o boot.o

# Compile kernel
gcc -m32 \
    -std=gnu99 \
    -ffreestanding \
    -fno-stack-protector \
    -fno-pie \
    -fno-pic \
    -fno-builtin \
    -mno-sse \
    -mno-mmx \
    -O0 \
    -Wall -Wextra \
    -Iinclude \
    -c kernel/kernel.c -o kernel.o

# Compile screen driver
gcc -m32 \
    -std=gnu99 \
    -ffreestanding \
    -fno-stack-protector \
    -fno-pie \
    -fno-pic \
    -fno-builtin \
    -mno-sse \
    -mno-mmx \
    -O0 \
    -Wall -Wextra \
    -Iinclude \
    -c screen/screen.c -o screen.o

# Compile keyboard driver
gcc -m32 \
    -std=gnu99 \
    -ffreestanding \
    -fno-stack-protector \
    -fno-pie \
    -fno-pic \
    -fno-builtin \
    -mno-sse \
    -mno-mmx \
    -O0 \
    -Wall -Wextra \
    -Iinclude \
    -c drivers/keyboard.c -o keyboard.o

gcc -m32 \
    -std=gnu99 \
    -ffreestanding \
    -fno-stack-protector \
    -fno-pie \
    -fno-pic \
    -fno-builtin \
    -mno-sse \
    -mno-mmx \
    -O0 \
    -Wall -Wextra \
    -Iinclude \
    -c shell/shell.c -o shell.o


# Link everything
ld -m elf_i386 \
    -T linker.ld \
    -o kernel.bin \
    boot.o kernel.o screen.o keyboard.o shell.o

# Verify Multiboot header
grub-file --is-x86-multiboot kernel.bin

#Prepare ISO direcotry
rm -rf iso_root

# Copy kernel to ISO boot directory
mkdir -p iso_root/boot/grub
cp boot/grub/grub.cfg iso_root/boot/grub/grub.cfg

cp kernel.bin iso_root/boot/kernel.bin

# Generate ISO
grub-mkrescue -o myos.iso iso_root

echo "================================"
echo "MyOS v0.2 build successful!"
echo "================================"

