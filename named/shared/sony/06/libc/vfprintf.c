/* vfprintf.c - filename ours, inferred from the adjacent vfprintf/_vfprintf_r. */
#include "stdio.h"
#include "snabi.h"
#include "snmath.h"

/* Limits observed in the conversion loops, names ours. */
enum { MAX_INTEGER_DIGITS = 162, MIN_DECIMAL_EXP = -1020 };
#define INITIAL_ERROR 5.551115123125783e-17  /* 2^-54 */

/* Tags used by fftoa in the low word of the double. */
#define TAG_MASK       0xffff0000U
#define TAG_INF        0x7ff00000
#define TAG_NEG_INF    0xfff00000
#define TAG_NAN        0x7ff80000
#define TAG_NAN_ALT    0x7ffc0000
#define TAG_NEG_NAN    0xfffc0000
#define TAG_INDEFINITE 0xfff80000

enum { FLUSH_BUFFER = 1, FLUSH_STREAM = 2 };
enum { WRITE_BUFFER_SIZE = 128 };
static int _vfwrite(int fd, const char *data, unsigned int size, int mode);

/* Round at the last supplied digit. Zero means carry out.
 * The original expects a digit before the guard when rounding up. */
SN_ABI
int strround(char *str, int len)
{
    if (len > 0 && str[--len] >= '5') {
        do {
            str[len] = '0';
        } while (--len > 0 && str[len] == '9');
        if (str[len] == '9')
            return 0;
        str[len]++;
    }
    return 1;
}

/* Reverse a terminated string in place. */
SN_ABI
char *strrev(char *str)
{
    int i, j;
    char temp;
    j = 0;
    while (str[j])
        j++;
    for (i = 0, j--; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
    return str;
}

/* Convert an integer to lower-case digits, negating only in base ten. */
SN_ABI
char *itoa(int value, char *str, int base)
{
    static char lower[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    int negative = value < 0;
    unsigned int magnitude = value;
    int i;

    if (negative && base == 10)
        magnitude = -magnitude;
    i = 0;
    do {
        str[i++] = lower[magnitude % base];
        magnitude /= base;
    } while (magnitude);
    if (negative)
        str[i++] = '-';
    str[i] = '\0';
    return strrev(str);
}

/* Format a double as fixed or exponential text in the shared output buffer. */
SN_ABI
char *fftoa(double value, int precision, char format, int trim)
{
    static char str[128];  /* guess from the distance to pch in .bss */
    char *digits;
    int exponent = 0, count = 0, places = precision;
    int digit, last, i, j, point;
    double integer, error;
    char temp;
    int tag;

    tag = lowWord(value);
    tag &= TAG_MASK;
    switch (tag) {
    case TAG_INF: return "Inf";
    case TAG_NEG_INF: return "-Inf";
    case TAG_NAN:
    case TAG_NAN_ALT:
    case TAG_NEG_NAN: return "NaN";
    case TAG_INDEFINITE: return "Ind";
    }
    if (value < 0.0) {
        str[0] = '-';
        digits = str + 1;
        value = 0.0 - value;
    } else
        digits = str;

    if (value >= 1.0) {
        integer = sn_floor(value);
        value -= integer;
        while (++exponent <= MAX_INTEGER_DIGITS) {
            digit = (int)sn_fmod(integer, 10.0);
            digits[count++] = '0' + digit;
            integer = (integer - digit) * 0.1;
            if (integer < 1.0)
                break;
        }
        for (i = 0, j = count - 1; i < j; i++, j--) {
            temp = digits[i];
            digits[i] = digits[j];
            digits[j] = temp;
        }
    }
    exponent = count;
    if (!exponent) {
        if (format == 'f')
            digits[count++] = '0';
        else {
            if (value != 0.0) {
                while ((value *= 10.0) < 1.0 && exponent >= MIN_DECIMAL_EXP)
                    exponent--;
                exponent--;
            }
            if (value >= 1.0) {
                value *= 0.1;
                places++;
            }
        }
    }

    if (exponent < 0)
        last = places;
    else if (format == 'f')
        last = places + (exponent > 0 ? exponent : 1);
    else
        last = places + 1;

    /* Generate one guard digit, stopping when the residual is near an endpoint. */
    error = INITIAL_ERROR;
    for (;;) {
        value *= 10.0;
        digit = (int)value;
        value -= digit;
        error *= 10.0;
        if (count >= last || value < error || value > 1.0 - error)
            break;
        digits[count++] = '0' + digit;
    }
    if (value >= 0.5)
        digit++;
    digits[count++] = '0' + digit;
    while (count <= last)
        digits[count++] = '0';
    if (!strround(digits, last + 1)) {
        digits[0] = '1';
        last++;
        exponent++;
    }

    if (precision) {
        point = format == 'f' && exponent > 0 ? exponent : 1;
        for (i = last; i > point; i--)
            digits[i] = digits[i - 1];
        digits[point] = '.';
    } else
        last--;
    if (trim) {
        while (last && digits[last] == '0')
            last--;
        if (digits[last] == '.')
            last--;
    }

    if (format != 'f') {
        digits[++last] = format;
        if (exponent >= 0) {
            if (exponent)
                exponent--;
            digits[++last] = '+';
            if (exponent < 10)
                digits[++last] = '0';
        } else {
            digits[++last] = '-';
            if (exponent > -10)
                digits[++last] = '0';
            exponent = -exponent;
        }
        itoa(exponent, digits + ++last, 10);
    } else
        digits[last + 1] = '\0';
    return str;
}

/* Forward a zero-length stream request. The executable passes mode 2
 * here, while only mode 1 forces _vfwrite to drain the buffer. */
SN_ABI
int _vfflush(FILE *stream)
{
    return _vfwrite(stream->_file, 0, 0, FLUSH_STREAM);
}

/* Buffer bytes for write, flushing a full buffer or an explicit request. */
SN_ABI
static int _vfwrite(int fd, const char *data, unsigned int size, int mode)
{
    static char pch[WRITE_BUFFER_SIZE];
    static int cumulative_written = 0;
    static char *pch_pointer = pch;
    unsigned int i;
    int written;

    if (mode == FLUSH_BUFFER) {
        written = write(fd, pch, cumulative_written);
        cumulative_written = 0;
        pch_pointer = pch;
        return written;
    }
    for (i = 0; i < size; i++) {
        *pch_pointer = data[i];
        pch_pointer++;
        if (++cumulative_written >= WRITE_BUFFER_SIZE) {
            written = write(fd, pch, cumulative_written);
            pch_pointer = pch;
            cumulative_written = 0;
            if (!written)
                return 0;
        }
    }
    return i;
}
