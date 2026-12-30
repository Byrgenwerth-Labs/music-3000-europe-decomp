#ifndef STRSCAN_H
#define STRSCAN_H

/* R5900 assembly shared by the newlib string routines.
 * A nonzero (x - BYTE_ONES) & ~x & BYTE_HIGHS signals a NUL byte.
 * Both masks start with three copies of 0x8080. Shifting that prefix
 * by nine and adding 0x0101 gives 0x0101010101010101 in 64 bits. */
#define MASK_PREFIX(reg) \
"    ori     " reg ", $0, 0x8080\n" \
"    dsll    " reg ", " reg ", 16\n" \
"    ori     " reg ", " reg ", 0x8080\n" \
"    dsll    " reg ", " reg ", 16\n" \
"    ori     " reg ", " reg ", 0x8080\n"

#define LOAD_BYTE_ONES(reg) \
    MASK_PREFIX(reg) \
"    dsll    " reg ", " reg ", 9\n" \
"    ori     " reg ", " reg ", 0x0101\n"

#define LOAD_BYTE_HIGHS(reg) \
    MASK_PREFIX(reg) \
"    dsll    " reg ", " reg ", 16\n" \
"    ori     " reg ", " reg ", 0x8080\n"

#endif
