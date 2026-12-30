#ifndef SNABI_H
#define SNABI_H

/* Our name for the SN library calling convention inferred from the
 * prologues. Request full EE quadwords when saving the frame pointer,
 * return address or saved integer registers. The compiler still decides
 * which registers a function uses. SN 991111b still saves fp as a
 * doubleword in fftoa and sn_log. */
#ifdef __R5900__
#define SN_ABI __attribute__(( \
    register_precision(fp, 128), register_precision(ra, 128), \
    register_precision(s0, 128), register_precision(s1, 128), \
    register_precision(s2, 128), register_precision(s3, 128), \
    register_precision(s4, 128), register_precision(s5, 128), \
    register_precision(s6, 128), register_precision(s7, 128)))
#else
#define SN_ABI
#endif

#endif
