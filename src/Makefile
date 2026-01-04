CROSS = aarch64-linux-gnu
CC    = $(CROSS)-gcc
LD    = $(CROSS)-ld
OBJCOPY = $(CROSS)-objcopy

CFLAGS = -ffreestanding -nostdlib -nostartfiles -Wall

all: kernel8.img

kernel8.img: start.o main.o uart.o gpio.o mailbox.o
	$(LD) -T linker.ld start.o main.o uart.o gpio.o mailbox.o -o kernel.elf
	$(OBJCOPY) kernel.elf -O binary kernel8.img

start.o: boot/start.S
	$(CC) $(CFLAGS) -c boot/start.S -o start.o

main.o: kernel/main.c
	$(CC) $(CFLAGS) -c kernel/main.c -o main.o

uart.o: kernel/uart.c
	$(CC) $(CFLAGS) -c kernel/uart.c -o uart.o
	
gpio.o: kernel/gpio.c
	$(CC) $(CFLAGS) -c kernel/gpio.c -o gpio.o

mailbox.o: kernel/mailbox.c
	$(CC) $(CFLAGS) -c kernel/mailbox.c -o mailbox.o

clean:
	rm -f *.o *.elf kernel8.img
