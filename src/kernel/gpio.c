#define MMIO_BASE 0xFE000000

#define GPFSEL1   (*(volatile unsigned int*)(MMIO_BASE + 0x200004))
#define GPPUD     (*(volatile unsigned int*)(MMIO_BASE + 0x200094))
#define GPPUDCLK0 (*(volatile unsigned int*)(MMIO_BASE + 0x200098))

static void delay(int count)
{
    while (count--) {
        asm volatile("nop");
    }
}

void gpio_uart_init(void)
{
    // GPIO14 / GPIO15 -> ALT0 (PL011)
    unsigned int r = GPFSEL1;
    r &= ~((7 << 12) | (7 << 15));
    r |=  (4 << 12) | (4 << 15);
    GPFSEL1 = r;

    // Disable pull-up / pull-down (和原生一致)
    GPPUD = 0;
    delay(150);
    GPPUDCLK0 = (1 << 14) | (1 << 15);
    delay(150);
    GPPUDCLK0 = 0;
}
