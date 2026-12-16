#include <stdint.h>
#include "uart.h"
#include "cmd.h"
#include "i2c.h"
#define LINE_MAX 64

static char     line[LINE_MAX];
static uint32_t line_len = 0;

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
    else if (str_eq(command, "I2C_ID"))
    {
        uint8_t id;

        if (i2c_read_reg(0x77, 0xD0, &id))
        {
            uart_puts("OK ");
            uart_put_hex(id);
            uart_puts("\r\n");
        }
        else
        {
            uart_puts("ERR I2C\r\n");
        }
    }
   
    else
    {
        uart_puts("ERR UNKNOWN\r\n");
    }
}

void cmd_feed(char c)
{
    if (c == '\r' || c == '\n')
    {
        if (line_len > 0)                   /* ignore empty lines */
        {
            line[line_len] = '\0';
            process_command(line);
            line_len = 0;
        }
    }
    else if (line_len < sizeof(line) - 1)   /* keep room for '\0' */
    {
        line[line_len++] = c;
    }
}
