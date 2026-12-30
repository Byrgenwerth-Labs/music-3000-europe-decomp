#ifndef SNMATH_H
#define SNMATH_H

/* Our name for a little-endian IEEE binary64 value and its two words. */
typedef union {
    double value;
    struct {
        unsigned int lo;
        int hi;
    } word;
} DoubleShape;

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

double sn_floor(double x);
double sn_fmod(double x, double y);
double sn_log(double x);
double sn_log10(double x);
#endif
