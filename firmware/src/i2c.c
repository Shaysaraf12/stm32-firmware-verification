#include <stdint.h>
#include "regs.h"
#include "systick.h"
#include "i2c.h"

#define I2C_TIMEOUT_MS 10

static void i2c_configure(void)
{
    I2C1_CR2 = 16;               /* peripheral clock: 16 MHz */
    I2C1_CCR = 80;               /* 100 kHz */
    I2C1_TRISE = 17;             /* maximum rise time */
    I2C1_CR1 |= (1U << 0);       /* PE: enable I2C (last) */

}

void i2c_init(void)
{
    RCC_AHB1ENR |= (1U << 1);    /* GPIOBEN */
    RCC_APB1ENR |= (1U << 21);   /* I2C1EN */

    /* PB6, PB7 -> alternate function mode */
    GPIOB_MODER &= ~(0xFU << 12);
    GPIOB_MODER |=  (0xAU << 12);

    /* PB6, PB7 -> open drain */
    GPIOB_OTYPER |= (1U << 6) | (1U << 7);

    /* PB6, PB7 -> AF4 (I2C1) */
    GPIOB_AFRL &= ~(0xFFU << 24);
    GPIOB_AFRL |=  (0x44U << 24);  
    i2c_configure();
}



/* Wait until a flag in SR1 is set.
   Returns 1 on success, 0 on NACK (AF) or timeout. */
static int i2c_wait(uint32_t flag)
{
    uint32_t start = systick_millis();

    while ((uint32_t)(systick_millis() - start) < I2C_TIMEOUT_MS)
    {
        if (I2C1_SR1 & flag)
        {
            return 1;
        }

        if (I2C1_SR1 & (1U << 10))          /* AF: no ACK from the device */
        {
            I2C1_SR1 &= ~(1U << 10);
            I2C1_CR1 |=  (1U << 9);          /* STOP */
            
            return 0;
        }
    }

    I2C1_CR1 |= (1U << 9);                  /* timeout: STOP */
    I2C1_CR1 |=  (1U << 15);
    I2C1_CR1 &= ~(1U << 15);
    i2c_configure();
    return 0;
}

int i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t *value)
{
    /* 1. START */
    I2C1_CR1 |= (1U << 8);
    if (!i2c_wait(1U << 0))                 /* SB */
        return 0;

    /* 2. Device address + write */
    I2C1_DR = (addr << 1);
    if (!i2c_wait(1U << 1))                 /* ADDR */
        return 0;
    (void)I2C1_SR2;                         /* clear ADDR */

    /* 3. Register number */
    I2C1_DR = reg;
    if (!i2c_wait(1U << 2))                 /* BTF */
        return 0;

    /* 4. Repeated START */
    I2C1_CR1 |= (1U << 8);
    if (!i2c_wait(1U << 0))                 /* SB */
        return 0;

    /* 5. Device address + read */
    I2C1_DR = (addr << 1) | 1U;
    if (!i2c_wait(1U << 1))                 /* ADDR */
        return 0;

    /* 6. Single byte: disable ACK, clear ADDR, then STOP */
    I2C1_CR1 &= ~(1U << 10);
    (void)I2C1_SR2;
    I2C1_CR1 |= (1U << 9);

    /* 7. Wait for the byte and read it */
    if (!i2c_wait(1U << 6))                 /* RXNE */
        return 0;
    *value = (uint8_t)I2C1_DR;

    return 1;
}
