#include <stdint.h>
#include "regs.h"
#include "systick.h"

static volatile uint32_t ms_ticks = 0;

void SysTick_Handler(void)
{
    ms_ticks++;
}

void systick_init(void)
{
    SYST_RVR = 16000 - 1;        /* 16 MHz / 16000 = 1 ms */
    SYST_CVR = 0;
    SYST_CSR = (1U << 0) | (1U << 1) | (1U << 2);   /* enable, interrupt, CPU clock */
}

uint32_t systick_millis(void)
{
    return ms_ticks;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;

    while ((uint32_t)(ms_ticks - start) < ms)
    {
    }
}
