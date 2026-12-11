/*
 * Linker script for STM32F407VG (ARM Cortex-M4)
 *   Flash: 1 MB   @ 0x08000000
 *   SRAM : 128 KB @ 0x20000000 (SRAM1 112 KB + SRAM2 16 KB, contiguous)
 */

/* The first function the CPU runs after reset */
ENTRY(Reset_Handler)

/* ---------- Part 1: the memories this chip has ---------- */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Top of the stack = end of RAM. The stack grows downwards from here. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* Minimum free RAM we want to keep for the stack (linker errors if not available) */
_min_stack_size = 0x1000;   /* 4 KB */

/* ---------- Part 2: what goes where ---------- */
SECTIONS
{
    /* Vector table: must be the very first thing in Flash */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Code and read-only constants */
    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* Where the initial values of .data are stored in Flash */
    _sidata = LOADADDR(.data);

    /* Initialized globals (e.g. int x = 5;): live in RAM, initial values kept in Flash */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH

    /* Zero-initialized globals (e.g. int counter;): live in RAM, nothing stored in Flash */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Fail the build if globals leave less than _min_stack_size for the stack */
    ASSERT(_ebss + _min_stack_size <= _estack, "Not enough RAM left for the stack")
}
