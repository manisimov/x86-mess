CC      = gcc
LD      = ld
QEMU    = qemu-system-x86_64

CFLAGS  = -m32 -ffreestanding -fno-stack-protector -fno-pie -Wall -Wextra -O0 -g -I./mypicolibc/install/include
ASFLAGS = -m32 -g
LDFLAGS = -m elf_i386 -nostdlib -static -T linker.ld -z max-page-size=0x1000

OBJS    = boot.o hello.o
TARGET  = hello.elf

.PHONY: all run clean

all: $(TARGET)

boot.o: boot.S
	$(CC) $(ASFLAGS) -c $< -o $@

hello.o: hello.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) $(OBJS) ./mypicolibc/install/lib/libc.a   -o $@

run: $(TARGET)
	$(QEMU) -m 128M -kernel $(TARGET) -no-reboot -serial mon:stdio -display none

run-gui: $(TARGET)
	$(QEMU) -m 128M -kernel $(TARGET) -no-reboot

clean:
	rm -f $(OBJS) $(TARGET)
