TARGET  = motor_test
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -O2 -ffreestanding -Wall
LDFLAGS = -T linker.ld -nostartfiles -nostdlib

all: $(TARGET).hex

$(TARGET).elf: startup.c main.c linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) startup.c main.c -o $(TARGET).elf
	$(SIZE) $(TARGET).elf

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $(TARGET).elf $(TARGET).hex

flash: $(TARGET).hex
	nrfjprog --program $(TARGET).hex --chiperase --verify -f nrf52
	nrfjprog --reset -f nrf52

clean:
	rm -f *.elf *.hex

.PHONY: all flash clean
