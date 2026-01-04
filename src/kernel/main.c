void uart_init(void);
void uart_puts(const char*);

void kernel_main(void)
{
    uart_init();

    while (1) {
        uart_puts("Hello M_OS!\n");
        for (volatile int i = 0; i < 1000000; i++);
    }
}