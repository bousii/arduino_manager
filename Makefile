# =============================
# Project configuration
# =============================

MCU = atmega328p
F_CPU = 16000000UL
TARGET = main
BAUD = 9600

SRC_DIRS = src drivers
BUILD_DIR = build
INCLUDE_DIRS = include

CC = avr-gcc
OBJCOPY = avr-objcopy
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Werror -I$(INCLUDE_DIRS)
LDFLAGS = -mmcu=$(MCU)

AVRDUDE = avrdude
AVRDUDE_PROGRAMMER = arduino
AVRDUDE_PORT = /dev/ttyACM0
AVRDUDE_BAUD = 115200

# =============================
# Sources and objects
# =============================

SRCS := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))

# Create build subdirectories mirroring source structure
OBJS_DIRS := $(sort $(dir $(OBJS)))

# =============================
# Default target
# =============================
all: $(BUILD_DIR)/$(TARGET).hex

# =============================
# Build rules
# =============================

# Build .elf
$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) $^ -o $@

# Build .hex from .elf
$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Compile .c to .o
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# =============================
# Flash
# =============================
flash: all
	$(AVRDUDE) -p $(MCU) -c $(AVRDUDE_PROGRAMMER) -P $(AVRDUDE_PORT) -b $(AVRDUDE_BAUD) -D -U flash:w:$(BUILD_DIR)/$(TARGET).hex:i

# =============================
# Clean
# =============================
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all flash clean
