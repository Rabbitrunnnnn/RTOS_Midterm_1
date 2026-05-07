#include "uart.h"

#include <stdint.h>

#define SYSCTL_RCGCUART (*(volatile uint32_t *)0x400FE618u)
#define SYSCTL_RCGCGPIO (*(volatile uint32_t *)0x400FE608u)
#define GPIOA_AFSEL (*(volatile uint32_t *)0x40004420u)
#define GPIOA_DEN (*(volatile uint32_t *)0x4000451Cu)
#define GPIOA_PCTL (*(volatile uint32_t *)0x4000452Cu)

#define UART0_DR (*(volatile uint32_t *)0x4000C000u)
#define UART0_FR (*(volatile uint32_t *)0x4000C018u)
#define UART0_IBRD (*(volatile uint32_t *)0x4000C024u)
#define UART0_FBRD (*(volatile uint32_t *)0x4000C028u)
#define UART0_LCRH (*(volatile uint32_t *)0x4000C02Cu)
#define UART0_CTL (*(volatile uint32_t *)0x4000C030u)

static void delay(volatile uint32_t n) {
    while (n-- > 0u) {
        __asm volatile("nop");
    }
}

void uart_init(void) {
    SYSCTL_RCGCUART |= 1u;
    SYSCTL_RCGCGPIO |= 1u;
    delay(2000u);

    GPIOA_AFSEL |= (1u << 0) | (1u << 1);
    GPIOA_DEN |= (1u << 0) | (1u << 1);
    GPIOA_PCTL &= ~0xFFu;
    GPIOA_PCTL |= 0x11u;

    UART0_CTL = 0u;
    UART0_IBRD = 8u;
    UART0_FBRD = 44u;
    UART0_LCRH = (0x3u << 5);
    UART0_CTL = (1u << 0) | (1u << 8) | (1u << 9);
}

void uart_putc(char c) {
    while ((UART0_FR & (1u << 5)) != 0u) {
    }
    UART0_DR = (uint32_t)c;
}

void uart_puts(const char *s) {
    while (*s != '\0') {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

void uart_put_u32(uint32_t v) {
    char buf[11];
    int i = 0;
    if (v == 0u) {
        uart_putc('0');
        return;
    }
    while ((v > 0u) && (i < 10)) {
        buf[i++] = (char)('0' + (v % 10u));
        v /= 10u;
    }
    while (i-- > 0) {
        uart_putc(buf[i]);
    }
}

int uart_getc_nonblocking(void) {
    if ((UART0_FR & (1u << 4)) != 0u) {
        return -1;
    }
    return (int)(UART0_DR & 0xFFu);
}
