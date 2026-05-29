#include <i2c.h>

/* Formula blindly taken from atmega328p datasheet */
#define BUS_SPEED ((FCPU / 100000) - 16) / 2

void i2c_init()
{
    write_reg8(&TWSR, 0);
    write_reg8(&TWBR, BUS_SPEED);
    set_bit(&TWSR, TWEN);
}

void i2c_start()
{
    write_reg8(&TWCR, (1 << TWINT) | (1 << TWSTA));
    while (!get_bit(&TWCR, TWINT));
}

void i2c_stop()
{
    write_reg8(&TWCR, (1 << TWINT) | (1 << TWSTO));
}

void i2c_write(unsigned char data)
{
    write_reg8(&TWDR, data);
    write_reg8(&TWCR, (1 << TWINT));
    while (!get_bit(&TWCR, TWINT));
}

unsigned char i2c_read_ack()
{
    write_reg8(&TWCR, (1 << TWINT) | (1 << TWEA));
    while (!get_bit(&TWCR, TWINT));
    return TWDR;
}

unsigned char i2c_read_nack()
{
    write_reg8(&TWCR, (1 << TWINT));
    while (!get_bit(&TWCR, TWINT));
    return TWDR;
}
