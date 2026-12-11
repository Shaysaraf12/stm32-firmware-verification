#include <stdint.h>

/* Register access: a volatile pointer to a fixed address */
#define REG(addr)   (*(volatile uint32_t *)(addr))

#define RCC_AHB1ENR   REG(0x40023830)
#define RCC_APB1ENR   REG(0x40023840)
#define GPIOA_MODER   REG(0x40020000)
#define GPIOA_AFRL    REG(0x40020020)
#define USART2_SR     REG(0x40004400)
#define USART2_DR     REG(0x40004404)
#define USART2_BRR    REG(0x40004408)
#define USART2_CR1    REG(0x4000440C)

static void uart_init(void) {

    /* TODO 1: Enable GPIOA and USART2 clocks */
    RCC_AHB1ENR |= (1U << 0);  // GPIOAEN
    RCC_APB1ENR |= (1U << 17); // USART2EN

    /* TODO 2: PA2 -> Alternate Function mode (10) */
    GPIOA_MODER &= ~(3U << 4); // Clear bits 5:4
    GPIOA_MODER |=  (2U << 4); // Set AF mode

    /* TODO 3: PA2 -> AF7 */
    GPIOA_AFRL &= ~(0xFU << 8); // Clear bits 11:8
    GPIOA_AFRL |=  (7U << 8);   // Set AF7

    /* TODO 4: Baud rate + enable transmitter and USART */
    USART2_BRR = 0x0683; // 9600 baud, assuming 16MHz USART clock

    USART2_CR1 |= (1U << 3); // TE: Transmitter Enable
    USART2_CR1 |= (1U << 13); // UE: USART Enable
    USART2_CR1 |= (1U << 2); // RE: Receiver Enable
}

static void uart_putc(char c) {

    // Wait until transmit data register is empty
    while (!(USART2_SR & (1U << 7))) {
    }

    // Write the character to the data register
    USART2_DR = c;
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s);
        s++;
    }
}

static char uart_getc(void)
{
    while (!(USART2_SR & (1U << 5))) {
        // Wait until RXNE = 1
    }

    return (char)USART2_DR;
}

 main(void)
{
    uart_init();
    uart_puts("Hello from STM32!\r\n");

    while (1) 
    {
        char c = uart_getc();  // קבלת תו
        uart_putc(c);          // שליחת אותו תו בחזרה
    }
}