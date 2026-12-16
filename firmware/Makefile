# Build firmware for STM32F407 (Cortex-M4), bare-metal, no vendor libraries

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

BUILD   = build
TARGET  = $(BUILD)/fw

SRCS    = startup/startup.c \
          src/main.c \
          src/uart.c \
          src/systick.c \
          src/i2c.c \
          src/cmd.c

OBJS    = $(SRCS:%.c=$(BUILD)/%.o)

CPU     = -mcpu=cortex-m4 -mthumb

CFLAGS  = $(CPU) -std=c11 -Wall -Wextra -Og -g \
          -ffreestanding -ffunction-sections -fdata-sections \
          -fno-tree-loop-distribute-patterns \
          -Iinclude

LDFLAGS = $(CPU) -nostdlib -T linker.ld \
          -Wl,--gc-sections -Wl,-Map=$(TARGET).map

.PHONY: all clean

all: $(TARGET).elf $(TARGET).bin
	$(SIZE) $(TARGET).elf

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -lgcc -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)
