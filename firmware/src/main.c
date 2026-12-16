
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

    while (1)
    {
        if (uart_rx_get(&c))
        {
            cmd_feed(c);
        }
    }
}
