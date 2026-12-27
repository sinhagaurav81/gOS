# gOS – A Hobby Operating System

**gOS** is a hobby operating system being developed from scratch using C and NASM Assembly.

The primary objective of this project is to understand how an operating system works internally, including the boot process, kernel development, hardware interaction, memory management, interrupts, and process management.

The project currently targets **32-bit x86 (IA-32) architecture** and uses GRUB as its bootloader.

---

## 1. Project Overview

### Current Version: v0.3

<badge color="success">v0.3 Completed</badge>

| Feature | Status |
|---|---|
| GRUB Multiboot bootloader | Completed |
| Kernel entry point | Completed |
| Basic kernel initialization | Completed |
| VGA text-mode screen output | Completed |
| Screen clearing and scrolling | Completed |
| Hardware cursor management | Completed |
| PS/2 keyboard input (polling) | Completed |
| Command-line shell | Completed |
| `help` command | Completed |
| `clear` command | Completed |
| `about` command | Completed |
| `version` command | Completed |
| `echo` command | Completed |

### Development Roadmap

| Version | Features | Status |
|---|---|---|
| v0.1 | Basic kernel and boot process | Completed |
| v0.2 | Screen and keyboard drivers | Completed |
| v0.3 | Command-line shell | Completed |
| v0.4 | GDT, IDT, hardware interrupts, PIC and timer | Planned |
| v0.5 | Memory management | Planned |
| v0.6 | Multitasking and task scheduling | Planned |
| v0.7 | Filesystem | Planned |
| v0.8 | Architecture abstraction | Planned |
| v0.9 | x86-64 support | Planned |
| v1.0 | Further OS features and ARM64 exploration | Planned |

---

## 2. Technology Stack

| Technology | Purpose |
|---|---|
| C | Kernel and driver development |
| NASM Assembly | Low-level CPU instructions and boot entry |
| GCC | C compiler |
| GNU Linker (`ld`) | Linking kernel object files |
| GRUB | Bootloader |
| Multiboot 1 | Kernel boot protocol |
| xorriso | ISO image generation |
| mtools | Disk image utilities |
| Oracle VirtualBox | Virtual machine and testing |
| Ubuntu Linux | Development and compilation environment |

---

## 3. Development Environment

### Operating System

The project is developed and compiled using:

- Ubuntu Linux (native installation or Ubuntu on WSL2).
- Windows 11 with WSL2 and Ubuntu is also supported.
- Oracle VirtualBox is used to run the generated ISO.

**Note:** Compilation is performed inside Ubuntu, not directly through Windows Command Prompt or PowerShell.

### Required Software and Tools

| Package | Purpose |
|---|---|
| `build-essential` | Essential compilation tools |
| `gcc` | C compiler |
| `gcc-multilib` | 32-bit compilation support |
| `nasm` | Assembly compiler |
| `grub-pc-bin` | GRUB BIOS boot modules |
| `grub-common` | GRUB utilities |
| `xorriso` | ISO image creation |
| `mtools` | Disk image utilities |
| `qemu-system-x86` | Optional QEMU emulator |

Oracle VirtualBox is installed separately on the host operating system.

---

## 4. Installing Development Tools

Open Ubuntu Terminal and update the package repository:

```bash
sudo apt update
```

Install all required packages:

```bash
sudo apt install -y \
    build-essential \
    gcc \
    gcc-multilib \
    nasm \
    grub-pc-bin \
    grub-common \
    xorriso \
    mtools \
    qemu-system-x86
```

### Verify Installation

Check the installed tools:

```bash
gcc --version
nasm --version
ld --version
grub-mkrescue --version
grub-file --version
xorriso --version
qemu-system-i386 --version
```

If these commands execute successfully, the development environment is ready.

---

## 5. Project Structure

The current project structure is:

```text
gOS/
│
├── boot/
│   ├── boot.asm
│   └── grub/
│       └── grub.cfg
│
├── drivers/
│   └── keyboard.c
│
├── kernel/
│   └── kernel.c
│
├── screen/
│   └── screen.c
│
├── shell/
│   └── shell.c
│
├── include/
│   ├── keyboard.h
│   ├── screen.h
│   └── shell.h
│
├── iso_root/
│   └── boot/
│       ├── kernel.bin
│       └── grub/
│           └── grub.cfg
│
├── linker.ld
├── build.sh
├── kernel.bin
└── gos.iso
```

### Directory Description

| Directory/File | Description |
|---|---|
| `boot/` | Assembly boot entry and GRUB configuration |
| `drivers/` | Hardware drivers, such as keyboard |
| `kernel/` | Main kernel initialization |
| `screen/` | VGA text-mode screen management |
| `shell/` | Command-line shell implementation |
| `include/` | Header files |
| `iso_root/` | Temporary directory used to prepare ISO contents |
| `linker.ld` | Linker script defining kernel memory layout |
| `build.sh` | Automated build script |
| `kernel.bin` | Compiled kernel executable |
| `gos.iso` | Bootable ISO image |

---

## 6. Compiling gOS

### Step 1: Open the project directory

```bash
cd ~/gos
```

Adjust the directory if your project is stored elsewhere.

### Step 2: Make the build script executable

```bash
chmod +x build.sh
```

### Step 3: Build the operating system

```bash
./build.sh
```

The build script performs the following operations:

1. Compiles the Assembly bootloader using NASM.
2. Compiles C source files using GCC in 32-bit freestanding mode.
3. Links all object files using the linker script.
4. Validates the Multiboot header using `grub-file`.
5. Creates the ISO staging directory.
6. Copies the kernel and GRUB configuration into the staging directory.
7. Generates the bootable ISO using `grub-mkrescue`.

### Expected Output

```text
================================
Building gOS v0.3
================================

[Compilation and linking output]

================================
gOS build successful!
================================
```

After successful compilation, the following files should exist:

```text
kernel.bin
gos.iso
```

### Step 4: Verify the ISO

Check the ISO contents:

```bash
xorriso -indev gos.iso -ls /boot
```

Expected:

```text
kernel.bin
grub
```

Check the GRUB configuration:

```bash
xorriso -indev gos.iso -ls /boot/grub
```

Expected:

```text
grub.cfg
```

---

## 7. Running gOS in Oracle VirtualBox

### Prerequisites

Install Oracle VirtualBox on your host operating system.

Official download:

https://www.virtualbox.org/wiki/Downloads

### Step 1: Create a Virtual Machine

Open Oracle VirtualBox and click **New**.

Use the following settings:

| Setting | Value |
|---|---|
| Name | gOS |
| Type | Other |
| Version | Other/Unknown |
| ISO Image | Select `gos.iso` |
| Unattended Installation | Disabled |

If VirtualBox asks for an OS type/version, select an appropriate Other/Unknown option.

### Step 2: Configure Hardware

Recommended virtual machine settings:

| Setting | Value |
|---|---|
| RAM | 512 MB |
| CPU | 1 |
| Hard Disk | No virtual hard disk required |
| Chipset | PIIX3 |
| Boot Order | Optical first |
| EFI | Disabled |

**Important:** The current gOS boot configuration uses GRUB's legacy BIOS-compatible `i386-pc` bootloader. Keep EFI disabled.

### Step 3: Attach the ISO

If VirtualBox is running on Windows while gOS is being compiled inside WSL2, copy the ISO from WSL to Windows.

For example:

```bash
cp ~/gos/gos.iso /mnt/c/Users/<WindowsUsername>/Downloads/gos.iso
```

Replace `<WindowsUsername>` with your Windows user directory name.

In VirtualBox:

1. Select the gOS virtual machine.
2. Open **Settings → Storage**.
3. Select the optical drive.
4. Choose `gos.iso`.
5. Click OK.

### Step 4: Start gOS

Select the virtual machine and click **Start**.

Expected boot sequence:

```text
VirtualBox
    |
    v
Virtual BIOS
    |
    v
GRUB Bootloader
    |
    v
Multiboot Kernel Loading
    |
    v
Assembly Entry Point (_start)
    |
    v
kernel_main()
    |
    v
gOS Shell
```

---

## 8. Available Shell Commands

gOS v0.3 includes a working command-line shell with five commands.

### `help`

Displays all available commands.

```text
gOS> help

Available commands:
  help       - Display available commands
  clear      - Clear the screen
  about      - About gOS
  version    - Display OS version
  echo       - Print a message
```

### `clear`

Clears the screen and returns the prompt to the top.

```text
gOS> clear
```

### `about`

Displays information about gOS.

```text
gOS> about

gOS - A simple hobby operating system.

A simple hobby operating system.
Developed from scratch using C and Assembly.
Currently running on 32-bit x86 architecture.
```

### `version`

Displays the current OS version.

```text
gOS> version

gOS version 0.3
```

### `echo`

Prints the supplied message.

```text
gOS> echo Hello World

Hello World
```

### Example Shell Session

```text
========================================
             Welcome to gOS
========================================

gOS v0.3
Kernel initialized successfully.
Type 'help' to see available commands.

gOS> help

Available commands:
  help       - Display available commands
  clear      - Clear the screen
  about      - About gOS
  version    - Display OS version
  echo       - Print a message

gOS> version
gOS version 0.3

gOS> echo Hello World
Hello World

gOS> about
gOS - A simple hobby operating system.

gOS> clear
```

---

## 9. Troubleshooting

### Problem: GRUB cannot find the kernel

Example:

```text
error: file '/boot/kernel.bin' not found
```

Check that the kernel is copied into the ISO staging directory:

```bash
ls -l iso_root/boot/kernel.bin
```

Also verify that the ISO contains the kernel:

```bash
xorriso -indev gos.iso -ls /boot
```

### Problem: xorriso reports that the ISO file size has changed

Do not generate the ISO using:

```bash
grub-mkrescue -o gos.iso .
```

This attempts to include the output ISO inside the ISO itself.

Instead, use a dedicated staging directory:

```bash
grub-mkrescue -o gos.iso iso_root
```

### Problem: VirtualBox displays a black screen

Check the following:

- EFI is disabled.
- The ISO is attached correctly.
- Optical boot is enabled.
- The Multiboot header is valid.

Validate the kernel:

```bash
grub-file --is-x86-multiboot kernel.bin
```

A successful validation returns exit status `0`.

### Problem: Keyboard input does not work

The current keyboard driver uses polling of the PS/2 controller.

Check that the virtual machine has a compatible keyboard controller and that keyboard input is being captured by VirtualBox.

---

## 10. Important Technical Details

### Kernel Architecture

Current target architecture:

```text
x86 (32-bit / IA-32)
```

### Memory Layout

The linker script starts the kernel at:

```text
0x00100000
```

This corresponds to 1 MB of physical memory.

### Boot Protocol

```text
GRUB Multiboot 1
```

### Screen Output

The current screen driver uses legacy VGA text-mode memory:

```text
0xB8000
```

### Keyboard Input

The current keyboard driver uses PS/2 I/O ports:

```text
0x60 - Keyboard data port
0x64 - Keyboard status/command port
```

Keyboard input is currently handled using polling rather than hardware interrupts.

### Compiler Configuration

The kernel is compiled using:

```bash
-m32
-ffreestanding
-fno-stack-protector
-fno-pie
-fno-pic
-fno-builtin
-mno-sse
-mno-mmx
```

These flags help create a freestanding 32-bit kernel without relying on the normal operating system runtime.

---

## 11. Development Notes

- gOS is an experimental hobby operating system and is not intended for production use.
- The current implementation targets legacy BIOS-based x86 virtual machines.
- The kernel is built as a 32-bit ELF executable.
- The ISO is bootable but does not currently install the operating system onto a physical or virtual hard disk.
- Most hardware functionality is implemented specifically for the current x86 environment.
- Future versions may introduce architecture abstraction and support for additional CPU architectures.

---

## 12. Future Goals

The long-term goal is to evolve gOS into a functional operating system with:

- Interrupt-driven hardware interaction.
- Physical and virtual memory management.
- Multitasking and process scheduling.
- Filesystem support.
- A more capable command-line shell.
- Device drivers.
- x86-64 and potentially ARM64 support.

---

**Project:** gOS – A Hobby Operating System  
**Current Version:** v0.3  
**Languages:** C and NASM Assembly  
**Architecture:** 32-bit x86  
**Bootloader:** GRUB (Multiboot 1)  
**Development Environment:** Ubuntu Linux / WSL2  
**Virtualization:** Oracle VirtualBox
