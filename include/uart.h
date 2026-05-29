#ifndef UART_H
#define UART_H

#include "stdint.h"

void uart_init();
void uart_transmit(unsigned char);
void uart_write_str(const char *);
unsigned char uart_receive();

#endif
