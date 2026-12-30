#ifndef SNMATH_H
#define SNMATH_H

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/* Word layout and accessors adapted from newlib 1.8.2 libm/common/fdlibm.h, little-endian. */
typedef union {
    double value;
    struct {
        unsigned int lsw;
        unsigned int msw;
    } parts;
} ieee_double_shape_type;

/* Split the binary64 representation into high and low words. */
static inline void extractWords(double value, int *high, unsigned int *low)
{
    ieee_double_shape_type number;
    number.value = value;
    *high = number.parts.msw;
    *low = number.parts.lsw;
}

/* Read the word containing the sign and exponent. */
static inline int highWord(double value)
{
    ieee_double_shape_type number;
    number.value = value;
    return number.parts.msw;
}

/* Read the low fraction word, also used for the SN formatter's tags. */
static inline unsigned int lowWord(double value)
{
    ieee_double_shape_type number;
    number.value = value;
    return number.parts.lsw;
}

/* Construct a binary64 value from its two words. */
static inline double fromWords(unsigned int high, unsigned int low)
{
    ieee_double_shape_type number;
    number.parts.msw = high;
    number.parts.lsw = low;
    return number.value;
}

/* Replace the sign, exponent and upper fraction, retaining the lower bits. */
static inline double withHighWord(double value, unsigned int high)
{
    ieee_double_shape_type number;
    number.value = value;
    number.parts.msw = high;
    return number.value;
}

/* Binary64 fields in the most significant word. */
#define SIGN_BIT 0x80000000U
#define ABS_MASK 0x7fffffff
#define EXP_MASK 0x7ff00000
#define FRACTION 0x000fffff
#define HIDDEN_BIT 0x00100000
#define EXP_BIAS 1023
#define HIGH_BITS 20
#define FRAC_BITS 52
#define MIN_EXP (-1022)
#define ONE_HIGH 0x3ff00000

/* EE software double addition. */
double dpadd(double x, double y);

double sn_floor(double x);
double sn_fmod(double x, double y);
double sn_log(double x);
double sn_log10(double x);
#endif
