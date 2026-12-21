#ifndef UTILS_H
#define UTILS_H

/*
#define BIT(n)            (1UL << (n))
#define SET_BIT(reg, n)   ((reg) |= BIT(n))
#define CLEAR_BIT(reg, n) ((reg) &= ~BIT(n))
#define TOGGLE_BIT(reg, n) ((reg) ^= BIT(n))
#define READ_BIT(reg, n)  (((reg) >> (n)) & 1UL)
#define MODIFY_REG(reg, clear_mask, set_mask) ((reg) = (((reg) & ~(clear_mask)) | (set_mask)))


#define SOME_REG (*(volatile uint8_t *)0x1C)
*/

#include <stdint.h>

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

static inline uint16_t u16_read_stable(uint16_t val) {
    union {
        uint16_t u16;
        uint8_t  b[2];
    } v;
    uint8_t hi1, hi2;

    do {
        hi1    = ((volatile uint8_t *)&val)[1];   // старший байт
        v.b[0] = ((volatile uint8_t *)&val)[0];   // младший байт
        hi2    = ((volatile uint8_t *)&val)[1];   // старший ещё раз
    } while (hi1 != hi2);

    v.b[1] = hi2;
    return v.u16;
}

#endif // UTILS_H