#ifndef I2C_H
#define I2C_H

#include <avr/io.h>
#include <time.h>
#include <util/delay.h>
#include <reg_util.h>

void i2c_init();
void i2c_start();
void i2c_stop();
void i2c_write(unsigned char data);
unsigned char i2c_read_ack();
unsigned char i2c_read_nack();

#endif
