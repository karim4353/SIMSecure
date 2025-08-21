CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m3 -mthumb -Wall -O2 -I src -I include
LDFLAGS = -T board/stm32f103/linker.ld -nostdlib

OBJS = build/main.o build/uart.o build/at_handler.o build/sms_parser.o \
       build/eeprom_24lc256.o build/otp.o build/whitelist.o build/command_exec.o \
       build/firewall.o build/aes_wrapper.o build/stm32_hal_wrappers.o

all: build/simsecure.elf

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/uart/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

# Similar for other subdirs...

build/simsecure.elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ -lstm32f1xx_hal

build:
	mkdir -p build

clean:
	rm -rf build