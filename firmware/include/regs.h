/*
 * STM32F407 register addresses used by the drivers (from RM0090).
 */
#ifndef REGS_H
#define REGS_H

#include <stdint.h>

/* Register access: a volatile pointer to a fixed address */
#define REG(addr)   (*(volatile uint32_t *)(addr))

/* RCC: peripheral clocks */
#define RCC_AHB1ENR    REG(0x40023830)
#define RCC_APB1ENR    REG(0x40023840)

/* GPIOA */
#define GPIOA_MODER    REG(0x40020000)
#define GPIOA_AFRL     REG(0x40020020)

/* GPIOB */
#define GPIOB_MODER    REG(0x40020400)
#define GPIOB_OTYPER   REG(0x40020404)
#define GPIOB_AFRL     REG(0x40020420)

/* USART2 */
#define USART2_SR      REG(0x40004400)
#define USART2_DR      REG(0x40004404)
#define USART2_BRR     REG(0x40004408)
#define USART2_CR1     REG(0x4000440C)

/* I2C1 */
#define I2C1_CR1       REG(0x40005400)
#define I2C1_CR2       REG(0x40005404)
#define I2C1_DR        REG(0x40005410)
#define I2C1_SR1       REG(0x40005414)
#define I2C1_SR2       REG(0x40005418)
#define I2C1_CCR       REG(0x4000541C)
#define I2C1_TRISE     REG(0x40005420)

/* Cortex-M4 core: NVIC and SysTick */
#define NVIC_ISER1     REG(0xE000E104)
#define SYST_CSR       REG(0xE000E010)
#define SYST_RVR       REG(0xE000E014)
#define SYST_CVR       REG(0xE000E018)

#endif /* REGS_H */
