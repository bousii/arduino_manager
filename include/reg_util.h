#ifndef REG_H
#define REG_H

#include "stdint.h"

#define BAUD 9600
#define FCPU 16000000UL

static inline void write_reg8(volatile uint8_t *reg, uint8_t val)
{
    *reg = val;
}

static inline uint8_t read_reg8(volatile uint8_t *reg)
{
    return *reg;
}

static inline void write_reg16(volatile uint16_t *reg, uint16_t val)
{
    *reg = val;
}

static inline uint16_t read_reg16(volatile uint16_t *reg)
{
    return *reg;
}

static inline void set_bit(volatile uint8_t *reg, uint8_t bit)
{
    *reg |= (1 << bit);
}

static inline uint8_t get_bit(volatile uint8_t *reg, uint8_t bit)
{
    return (*reg >> bit) & 1;
}

static inline void toggle_bit(volatile uint8_t *reg, uint8_t bit)
{
    *reg ^= (1 << bit);
}

static inline void clear_bit(volatile uint8_t *reg, uint8_t bit)
{
    *reg &= ~(1 << bit);
}

#endif
