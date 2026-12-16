/* SysTick: 1 ms system tick */
#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

void systick_init(void);
uint32_t systick_millis(void);   /* milliseconds since systick_init() */
void delay_ms(uint32_t ms);

#endif /* SYSTICK_H */
