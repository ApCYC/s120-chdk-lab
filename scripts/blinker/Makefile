CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

CHDK_DIR = ../../chdk
DANCE    = $(CHDK_DIR)/tools/dancingbits
LD_SCRIPT = $(CHDK_DIR)/tools/link-boot.ld

CFLAGS  = -march=armv7-r -mthumb -Os -fno-inline -fno-strict-aliasing -Wall -Wextra -nostdinc
LDFLAGS = -nostdlib -Wl,--allow-shlib-undefined -Wl,-EL,-T,$(LD_SCRIPT) -Wl,-N,-Ttext,0x8000

all: DISKBOOT.BIN

entry.o: entry.S
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.elf: entry.o main.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

main.bin: main.elf
	$(OBJCOPY) -O binary $< $@

DISKBOOT.BIN: main.bin
	$(DANCE) $< $@ 11

disasm: main.elf
	$(OBJDUMP) -d $<

clean:
	rm -f entry.o main.o main.elf main.bin DISKBOOT.BIN

.PHONY: all disasm clean
