#include <avr/io.h>
#include <time.h>
#include <util/delay.h>
#include <reg_util.h>

/*
 * Bare-metal driver for the
 * onboard USART of the Arduino UNO R3
 * with atmega328p processor
 * Owen Giles 2025
 */

/*
 * General UART Register summary (from atmega328p datasheet):
 * UDR0 : USART I/O Register
 * UBRR0H : USART Baud Rate High (only lower four bits)
 * UBRR0L USART Baud Rate Low
 */

#define UBRR_VALUE ((FCPU / (16UL * BAUD)) - 1)


void uart_init()
{
    /* Set Baud Rate */
    write_reg8(&UBRR0L, (uint8_t)UBRR_VALUE & 0xFF);
    write_reg8(&UBRR0H, (uint8_t)(UBRR_VALUE >> 8));

    /* Enable RX and TX */
    set_bit(&UCSR0B, RXEN0);
    set_bit(&UCSR0B, TXEN0);

    /* Set control register */
    set_bit(&UCSR0C, UCSZ00);
    set_bit(&UCSR0C, UCSZ01);

}

void uart_transmit(unsigned char data)
{
    /* Non interrupts at first */
    while (!get_bit(&UCSR0A, UDRE0));
    write_reg8(&UDR0, data);
}

unsigned char uart_receive()
{
    /* Still polling */
    while (!get_bit(&UCSR0A, RXC0));
    return (unsigned char)UDR0;
}

void uart_write_str(const char *str)
{
    if (str == NULL)
    {
        return;
    }
    while (*str)
    {
        uart_transmit(*str++);
    }
}
