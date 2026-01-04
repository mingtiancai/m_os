#define MMIO_BASE 0xFE000000

#define MBOX_BASE (MMIO_BASE + 0xB880)
#define MBOX_READ  (*(volatile unsigned int*)(MBOX_BASE + 0x00))
#define MBOX_STATUS (*(volatile unsigned int*)(MBOX_BASE + 0x18))
#define MBOX_WRITE (*(volatile unsigned int*)(MBOX_BASE + 0x20))

#define MBOX_FULL  0x80000000
#define MBOX_EMPTY 0x40000000
#define MBOX_CH_PROP 8

volatile unsigned int mbox[36] __attribute__((aligned(16)));

int mailbox_call(unsigned char ch)
{
    unsigned int r = ((unsigned int)((long)&mbox) & ~0xF) | (ch & 0xF);

    while (MBOX_STATUS & MBOX_FULL);
    MBOX_WRITE = r;

    while (1) {
        while (MBOX_STATUS & MBOX_EMPTY);
        if (MBOX_READ == r)
            return mbox[1] == 0x80000000;
    }
}

void uart_clock_init(void)
{
    mbox[0] = 9 * 4;
    mbox[1] = 0;

    mbox[2] = 0x38002;   // Set clock rate
    mbox[3] = 12;
    mbox[4] = 8;
    mbox[5] = 2;        // UART clock id
    mbox[6] = 48000000; // 48 MHz
    mbox[7] = 0;

    mbox[8] = 0;
    mailbox_call(MBOX_CH_PROP);
}
