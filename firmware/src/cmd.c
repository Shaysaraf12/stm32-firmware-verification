#include <stdint.h>
#include "uart.h"
#include "cmd.h"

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
