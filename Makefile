TARGET := namsson_rtos

CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

CPU_FLAGS := -mcpu=cortex-m3 -mthumb
COMMON_FLAGS := -ffreestanding -fno-builtin -fdata-sections -ffunction-sections -Wall -Wextra -O0 -g3
CFLAGS := $(CPU_FLAGS) $(COMMON_FLAGS) -Iinclude
LDFLAGS := $(CPU_FLAGS) -T scripts/linker.ld -nostdlib -Wl,--gc-sections -Wl,-Map,build/$(TARGET).map

SRCS := \
	startup/startup.c \
	src/main.c \
	src/cli.c \
	src/rtos.c \
	kernel/scheduler.c \
	kernel/task.c \
	drivers/uart.c \
	drivers/systick.c \
	drivers/nvic.c

OBJS := $(patsubst %.c,build/%.o,$(SRCS))

.PHONY: all clean run run-gui

all: build/$(TARGET).elf build/$(TARGET).bin

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

build/$(TARGET).bin: build/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

run: build/$(TARGET).elf
	qemu-system-arm -machine lm3s6965evb -nographic -kernel $<

run-gui: build/$(TARGET).elf
	qemu-system-arm -machine lm3s6965evb -serial stdio -kernel $<

clean:
	$(RM) -r build/*
