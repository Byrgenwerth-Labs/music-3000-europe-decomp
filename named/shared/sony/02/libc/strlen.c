/* newlib libc/machine/r5900/strlen.S (guess from the SLES_501.82 debug records).
 * The original uses R5900 assembly, wrapped here for fm.py. */
#include "strscan.h"

/* Count the bytes before NUL at a0, retaining the start in a3. */
__asm__(
".text\n"
".set noreorder\n"
".globl strlen\n"
".ent strlen\n"
"strlen:\n"
"    andi    $2, $4, 7\n"
"    bnez    $2, $Lbytes\n"
"     move   $7, $4\n"
"    andi    $3, $4, 0xf\n"
    LOAD_BYTE_ONES("$2")
"    bnez    $3, $Ldouble\n"
"     move   $5, $4\n"
"    lq      $3, 0($5)\n"
"    pcpyld  $8, $2, $2\n"
    LOAD_BYTE_HIGHS("$4")
"    psubb   $2, $3, $8\n"
"    pnor    $3, $0, $3\n"
"    pcpyld  $9, $4, $4\n"
"    pand    $2, $2, $3\n"
"    pand    $2, $2, $9\n"
"    pcpyud  $3, $2, $8\n"
"    or      $6, $3, $2\n"
"    bnel    $6, $0, $Lbytes\n"
"     move   $4, $5\n"
"    addiu   $5, $5, 0x10\n"

    /* Scan aligned quadwords */
"$Lquads:\n"
"    lq      $2, 0($5)\n"
"    pnor    $3, $0, $2\n"
"    psubb   $2, $2, $8\n"
"    pand    $2, $2, $3\n"
"    pand    $4, $2, $9\n"
"    pcpyud  $3, $4, $6\n"
"    or      $3, $3, $4\n"
"    beql    $3, $0, $Lquads\n"
"     addiu  $5, $5, 0x10\n"
"    b       $Lbytes\n"
"     move   $4, $5\n"

    /* Doubleword path */
"$Ldouble:\n"
"    ld      $3, 0($5)\n"
    LOAD_BYTE_HIGHS("$4")
"    dsubu   $2, $3, $2\n"
"    nor     $3, $0, $3\n"
"    and     $2, $2, $3\n"
"    and     $2, $2, $4\n"
"    bnel    $2, $0, $Lbytes\n"
"     move   $4, $5\n"
    LOAD_BYTE_ONES("$6")
"    addiu   $5, $5, 8\n"

    /* Scan aligned doublewords */
"$Ldoubles:\n"
"    ld      $2, 0($5)\n"
"    nor     $3, $0, $2\n"
"    dsubu   $2, $2, $6\n"
"    and     $2, $2, $3\n"
"    and     $2, $2, $4\n"
"    beql    $2, $0, $Ldoubles\n"
"     addiu  $5, $5, 8\n"
"    move    $4, $5\n"

    /* Locate NUL within the final block */
"$Lbytes:\n"
"    lb      $2, 0($4)\n"
"    nop\n"
"    nop\n"
"    nop\n"
"    nop\n"
"    bnel    $2, $0, $Lbytes\n"
"     addiu  $4, $4, 1\n"
"    jr      $31\n"
"     subu   $2, $4, $7\n"
".end strlen\n"
".set reorder\n"
);
