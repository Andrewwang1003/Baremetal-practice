# target hardware
MCU = atmega328p
F_CPU = 16000000UL

# programmer 
PROGRAMMER = arduino
PORT       = /dev/cu.usbmodem11201
BAUD       = 115200

# --- tools ---
CC      = avr-gcc
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE    = avr-size

# --- flags ---
CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -g -Wall -Wextra
LDFLAGS = -mmcu=$(MCU)

.PHONY: flash assembly clean all assembly_C size screen locate

all:main.hex

flash:main.hex
	@echo "flashing MCU"
	avrdude -v -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -b $(BAUD) -D -U flash:w:main.hex

main.hex:main.elf
	$(OBJCOPY) -O ihex -R .eeprom main.elf main.hex

main.elf:main.o
	$(CC) $(LDFLAGS) main.o -o main.elf
	
main.o:main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

assembly:main.elf
	@echo "creating assembly"
	$(OBJDUMP) -d main.elf > main.lst

assembly_C:main.elf
	@echo "creating assembly with C"
	$(OBJDUMP) -d  -S main.elf > main.lst

clean:
	@echo "Removing everything except source files"
	rm -f main.o main.hex main.elf main.lst

locate:
	ls /dev/cu.*

screen: 
	screen /dev/cu.usbmodem11201 9600


size:main.elf
	$(SIZE) --mcu=$(MCU) -C main.elf