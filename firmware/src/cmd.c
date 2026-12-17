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

static int str_starts(const char *s, const char *prefix)
{
    while (*prefix != '\0')
    {
        if (*s != *prefix)
        {
            return 0;
        }

        s++;
        prefix++;
    }

    return 1;
}

static int hex_digit(char c)
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }

    if (c >= 'A' && c <= 'F')
    {
        return c - 'A' + 10;
    }

    return -1;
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
    else if (str_starts(command, "I2C_READ "))
    {
        int addr_hi = hex_digit(command[9]);
        int addr_lo = hex_digit(command[10]);

        int reg_hi = hex_digit(command[12]);
        int reg_lo = hex_digit(command[13]);

        if (addr_hi < 0 || addr_lo < 0 ||
            reg_hi < 0 || reg_lo < 0 || 
            command[11] != ' ' || command[14] != '\0')
        {
            uart_puts("ERR ARGS\r\n");
            return;
        }

        uint8_t addr = (addr_hi << 4) | addr_lo;
        uint8_t reg = (reg_hi << 4) | reg_lo;

        uint8_t id;

        if (i2c_read_reg(addr, reg, &id))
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


