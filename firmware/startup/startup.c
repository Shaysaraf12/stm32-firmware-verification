#include <stdint.h>

/* Symbols defined in linker.ld */
extern uint32_t _estack;
extern uint32_t _sidata;   /* start of .data initial values in Flash */
extern uint32_t _sdata;    /* start of .data in RAM */
extern uint32_t _edata;    /* end of .data in RAM */
extern uint32_t _sbss;     /* start of .bss in RAM */
extern uint32_t _ebss;     /* end of .bss in RAM */

int main(void);

void Reset_Handler(void);
void Default_Handler(void);
void USART2_IRQHandler(void);
void SysTick_Handler(void);

/* Vector table: placed first in Flash by the linker (.isr_vector) */
__attribute__((section(".isr_vector"), used))
void (* const vector_table[55])(void)= {
    (void (*)(void))&_estack,   /* 0: initial stack pointer */
    Reset_Handler,              /* 1: reset */
    Default_Handler,            /* 2: NMI */
    Default_Handler,           /* 3: HardFault */
    [4 ... 14] = Default_Handler,
    [15] = SysTick_Handler,    /* 15: SysTick */
    [16 ... 53] = Default_Handler,
    [54] = USART2_IRQHandler         
   
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    uint32_t *bss = &_sbss;

    while (bss < &_ebss)
    {
        *bss++ = 0;
    }

    main();

    while (1)
    {
    }
}

void Default_Handler(void)
{
    while (1) { }
}

