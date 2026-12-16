#include <stdint.h>
#include "uart.h"
#include "systick.h"
#include "i2c.h"
#include "cmd.h"

int main(void)
{
    char c;

    uart_init();
    i2c_init();
    systick_init();

    /* Temporary test: read the BMP180 chip ID (should be 0x55 = 'U') */
    uint8_t id;
    if (i2c_read_reg(0x77, 0xD0, &id))
    {
        uart_putc(id);
    }
    else
    {
        uart_puts("I2C ERR\r\n");
    }

    while (1)
    {
        if (uart_rx_get(&c))
        {
            cmd_feed(c);
        }
    }
}
