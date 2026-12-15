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
#define NVIC_ISER1    REG(0xE000E104)
#define SYST_CSR      REG(0xE000E010)
#define SYST_RVR      REG(0xE000E014)
#define SYST_CVR      REG(0xE000E018)

#define GPIOB_MODER    REG(0x40020400)
#define GPIOB_OTYPER   REG(0x40020404)
#define GPIOB_AFRL     REG(0x40020420)

#define I2C1_CR1       REG(0x40005400)
#define I2C1_CR2       REG(0x40005404)
#define I2C1_CCR       REG(0x4000541C)
#define I2C1_TRISE     REG(0x40005420)


#define RX_BUF_SIZE 64

static volatile uint32_t ms_ticks = 0;
static volatile char rx_buf[RX_BUF_SIZE];
static volatile uint32_t rx_head = 0;   /* written by the interrupt */
static volatile uint32_t rx_tail = 0;   /* written by main */
static char line[64];
static uint32_t line_len = 0;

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
    USART2_CR1 |= (1U << 5);  // Enable interrupt when a character is received (RXNEIE)
    NVIC_ISER1 |= (1U << 6);  // Enable USART2 interrupt in the NVIC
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



void USART2_IRQHandler(void)
{
    char c = (char)USART2_DR;

    uint32_t next = (rx_head + 1) % RX_BUF_SIZE;

    if (next != rx_tail)
    {
        rx_buf[rx_head] = c;
        rx_head = next;
    }
}

/* Returns 1 and puts a char in *c if one is waiting, otherwise returns 0 */
static int rx_get(char *c)
{
    if (rx_head == rx_tail)
    {
        return 0;
    }

    *c = rx_buf[rx_tail];

    rx_tail = (rx_tail + 1) % RX_BUF_SIZE;

    return 1;
}

void SysTick_Handler(void)
{
    ms_ticks++;
}

void systick_init(void)
{
    SYST_RVR = 16000 - 1;
    SYST_CVR = 0;
    SYST_CSR = (1U << 0) | (1U << 1) | (1U << 2);
}

void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;

    while ((uint32_t)(ms_ticks - start) < ms)
    {
    }
}
static int str_eq(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a != *b)
        {
            return 0;
        }

        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0');
}

static void process_command(const char *command)
{
    if (str_eq(command, "PING"))
    {
        uart_puts("OK PONG\r\n");
    }
    else
    {
        uart_puts("ERR UNKNOWN\r\n");
    }
}
static void i2c_init(void)
{
    // Enable GPIOB clock
    RCC_AHB1ENR |= (1U << 1);

    // Enable I2C1 clock
    RCC_APB1ENR |= (1U << 21);
    // Configure PB6 and PB7 as Alternate Function
   GPIOB_MODER &= ~(0xFU << 12);
    GPIOB_MODER |=  (0xAU << 12);
    // Configure PB6 and PB7 as Open Drain
    GPIOB_OTYPER |= (1U << 6) | (1 << 7);

    // Configure PB6 and PB7 to AF4 (I2C1)
    GPIOB_AFRL &= ~(0xFFU << 24);
    GPIOB_AFRL |= (0x44U << 24);
    // Configure I2C clock frequency
    I2C1_CR2 = 16;
    // Configure I2C speed to 100kHz
    I2C1_CCR = 80;

    // Configure maximum rise time
    I2C1_TRISE = 17;

    // Enable I2C peripheral
    I2C1_CR1 |= (1 << 0);
}

int main(void)
{
    char c;

    uart_init();
    i2c_init();

    while (1)
    {
        if (rx_get(&c))
        {
            if (c == '\r' || c == '\n')
            {
                if (line_len > 0)
                {
                    line[line_len] = '\0';
                    process_command(line);
                    line_len = 0;
                }
            }
            else
            {
                if (line_len < sizeof(line) - 1)
                {
                    line[line_len++] = c;
                }
            }
        }
    }
}