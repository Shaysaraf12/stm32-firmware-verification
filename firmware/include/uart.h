/* USART2 driver: blocking transmit, interrupt-driven receive with a ring buffer */
#ifndef UART_H
#define UART_H
#include <stdint.h>

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *s);
void uart_put_hex(uint8_t v);

/* Returns 1 and puts a char in *c if one is waiting, otherwise returns 0 */
int uart_rx_get(char *c);

#endif /* UART_H */
