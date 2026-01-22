# Bare-metal PL011 UART example for QEMU virt
# Generates both ELF and BIN

CROSS   := arm-none-eabi-
CC      := $(CROSS)gcc
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy

# Target configuration
CPU     := cortex-a15
TEXT_BASE := 0x42000000
KERNEL := u-boot

CFLAGS  := -mcpu=$(CPU) -ffreestanding -O2 -Wall -Wextra \
           -fno-builtin -fno-stack-protector
LDFLAGS := -nostdlib -T linker.ld

SRCS    := start.S main.c
OBJS    := $(SRCS:.c=.o)
OBJS    := $(OBJS:.S=.o)

ELF     := Hello_World.elf
BIN     := Hello_World.bin

.PHONY: all clean run

all: $(ELF) $(BIN)

# Link ELF
$(ELF): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

# ELF -> raw binary
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Compile C
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile assembly
%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(ELF) $(BIN)

# Run raw binary using QEMU loader
run: $(BIN)
	qemu-system-arm \
		-M virt \
		-cpu $(CPU) \
		-nographic \
		-kernel $(KERNEL) \
		-device loader,file=$(BIN),addr=$(TEXT_BASE)

