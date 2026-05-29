#include <avr/io.h>
#include <util/delay.h>
#include <reg_util.h>
#include <uart.h>
#include <shell.h>
#include <string.h>

static shell sh;

typedef struct cmd {
    const char *name;
    void (*func)(void);
} cmd;

void cmd_help(void)
{
    uart_write_str("you need help\r\n");
}

void cmd_led(void)
{
    set_bit(&DDRB, PORTB5);
    toggle_bit(&PORTB, PORTB5);
}

static const cmd cmd_table[] =  {
    {"led", cmd_led},
    {"help", cmd_help},
};

int process_cmd()
{
    for (int i = 0; i < sizeof(cmd_table) / sizeof(cmd_table[0]); i++) {
        if (strcmp(sh.input_buf, cmd_table[i].name) == 0) {
            cmd_table[i].func();
            return 0;
        }
    }
    return -1;
}

void shell_recv()
{
    unsigned char in = uart_receive();

    if (in == '\r' || in == '\n')
    {
        uart_write_str("\r\n");
        if (process_cmd() == 0) {
            memcpy(sh.cmd_buf[sh.cmd_index++ % CMD_BUF_SIZE], sh.input_buf, INPUT_BUF_SIZE);
        }
        memset(sh.input_buf, 0, INPUT_BUF_SIZE);
        sh.input_len = 0;
        uart_write_str("> ");
    }
    else if (in == '\b' || in == 0x7F) {
        if (sh.input_len == 0) return;
        uart_write_str("\b \b");
        sh.input_buf[sh.input_len--] = '\0';
    }
    else if (sh.input_len < INPUT_BUF_SIZE - 1) {
        uart_transmit(in);
        sh.input_buf[sh.input_len++] = in;
    }

}

/* Set up command hist buf
 * Set up input buf
 * Set up UART
 * return negative if anythig fails
 */

int init_shell()
{
    uart_init();
    uart_write_str("> ");
    return 0;
}


int main(void)
{

    _delay_ms(100);
    if (init_shell() == -1)
    {
        goto error;
    }
    uart_init();
    while (1) {
        shell_recv();
    }

    return 0;

error:
    return -1;
}
