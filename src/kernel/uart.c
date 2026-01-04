#define MMIO_BASE  0xFE000000
#define UART0_BASE (MMIO_BASE + 0x201000)

#define UART_DR   (*(volatile unsigned int*)(UART0_BASE + 0x00))
#define UART_FR   (*(volatile unsigned int*)(UART0_BASE + 0x18))
#define UART_IBRD (*(volatile unsigned int*)(UART0_BASE + 0x24))
#define UART_FBRD (*(volatile unsigned int*)(UART0_BASE + 0x28))
#define UART_LCRH (*(volatile unsigned int*)(UART0_BASE + 0x2C))
#define UART_CR   (*(volatile unsigned int*)(UART0_BASE + 0x30))
#define UART_ICR  (*(volatile unsigned int*)(UART0_BASE + 0x44))

void uart_clock_init(void);
void gpio_uart_init(void);

void uart_init(void)
{
    uart_clock_init();  // 🔴 必须第一步
    gpio_uart_init();

    UART_CR = 0x0;
    UART_ICR = 0x7FF;

    // 115200 @ 48MHz
    UART_IBRD = 26;
    UART_FBRD = 3;

    UART_LCRH = (1 << 4) | (1 << 5) | (1 << 6);
    UART_CR = (1 << 0) | (1 << 8) | (1 << 9);
}

void uart_putc(char c)
{
    while (UART_FR & (1 << 5));
    UART_DR = c;
}


void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n')
            uart_putc('\r');
        uart_putc(*s++);
    }
}
