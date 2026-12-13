#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

static inline void port_out(uint16_t port, uint8_t val)
{
    asm volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t port_in(uint16_t port)
{
    uint8_t val;
    asm volatile("inb %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

/* 16550 UART on COM1 */
enum {
    UART_DATA = 0x3F8,
    UART_IER  = 0x3F9,
    UART_LCR  = 0x3FB,
    UART_MCR  = 0x3FC,
    UART_LSR  = 0x3FD,
};

static void serial_init(void)
{
    port_out(UART_DATA, 0x00);  /* disable interrupts */
    port_out(UART_LCR, 0xC0);   /* 13-bit divisor = 115200 baud */
    port_out(UART_IER, 0);
    port_out(UART_LCR, 0x03);   /* 8N1 */
    port_out(UART_MCR, 0x03);   /* DTR + RTS */
}

static void serial_putc(char c)
{
    while (!(port_in(UART_LSR) & 0x20))
        ;
    port_out(UART_DATA, (uint8_t)c);
}

/* VGA text-mode screen buffer, light gray on black */
static volatile uint16_t *const vga = (volatile uint16_t *)0xB8000;

static void vga_write(const char *s, volatile uint16_t *pos)
{
    while (*s && (size_t)(pos - vga) < VGA_WIDTH * VGA_HEIGHT) {
        if (*s == '\n')
            pos += VGA_WIDTH - (size_t)(pos - vga) % VGA_WIDTH;
        else
            *pos++ = (uint16_t)((uint16_t)0x07 << 8 | (uint8_t)*s);
        s++;
    }
}

char buf[128];

int main(unsigned int magic, unsigned int mb_info)
{
    (void)magic;
    (void)mb_info;
    char buf_local[128];

    volatile uint16_t *pos = vga;
    vga_write("Hello, World!\n", pos);
    vga_write("Multiboot kernel booted in 32-bit protected mode.\n", pos);

    serial_init();
    snprintf(buf, 128, "magic is %x %p\n", magic, buf);
    char *s = buf;
    while (*s)
        serial_putc(*s++);

    snprintf(buf_local, 128, "magic is %x from local buffer %p\n", magic, buf_local);
    s = buf_local;
    while (*s)
        serial_putc(*s++);

    for (;;)
        asm volatile("hlt");
    return 0;
}
