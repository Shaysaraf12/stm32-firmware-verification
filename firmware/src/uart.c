#include <stdint.h>
#include "regs.h"
#include "uart.h"

#define RX_BUF_SIZE 64

static volatile char     rx_buf[RX_BUF_SIZE];
static volatile uint32_t rx_head = 0;   /* written by the interrupt */
static volatile uint32_t rx_tail = 0;   /* written by main */

void uart_init(void)
{
    RCC_AHB1ENR |= (1U << 0);    /* GPIOAEN */
    RCC_APB1ENR |= (1U << 17);   /* USART2EN */

    /* PA2 -> alternate function mode (10) */
    GPIOA_MODER &= ~(3U << 4);
    GPIOA_MODER |=  (2U << 4);

    /* PA2 -> AF7 (USART2) */
    GPIOA_AFRL &= ~(0xFU << 8);
    GPIOA_AFRL |=  (7U << 8);

    USART2_BRR = 0x0683;         /* 9600 baud at 16 MHz */

    USART2_CR1 |= (1U << 3);     /* TE: transmitter enable */
    USART2_CR1 |= (1U << 13);    /* UE: USART enable */
    USART2_CR1 |= (1U << 2);     /* RE: receiver enable */
    USART2_CR1 |= (1U << 5);     /* RXNEIE: interrupt when a char is received */
    NVIC_ISER1 |= (1U << 6);     /* enable IRQ 38 (USART2) in the NVIC */
}

void uart_putc(char c)
{
    /* Wait until the transmit data register is empty (TXE) */
    while (!(USART2_SR & (1U << 7)))
    {
    }

    USART2_DR = c;
}

void uart_puts(const char *s)
{
    while (*s != '\0')
    {
        uart_putc(*s);
        s++;
    }
}

void USART2_IRQHandler(void)
{
    char c = (char)USART2_DR;

    uint32_t next = (rx_head + 1) % RX_BUF_SIZE;

    if (next != rx_tail)         /* if the buffer is full, drop the char */
    {
        rx_buf[rx_head] = c;
        rx_head = next;
    }
}

int uart_rx_get(char *c)
{
    if (rx_head == rx_tail)
    {
        return 0;
    }

    *c = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUF_SIZE;

    return 1;
}

void uart_put_hex(uint8_t v)
{
    const char *hex = "0123456789ABCDEF";

    uart_putc('0');
    uart_putc('x');

    uart_putc(hex[v >> 4]);
    uart_putc(hex[v & 0x0F]);
}