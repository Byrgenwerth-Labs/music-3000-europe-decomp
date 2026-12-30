/* newlib libc/machine/r5900/strcat.S (guess from the SLES_501.82 debug records).
 * The original uses R5900 assembly, wrapped here for fm.py. */
#include "strscan.h"

/* Find the NUL at the end of a0, then append a1 with strcpy. */
__asm__(
".text\n"
".set noreorder\n"
".globl strcat\n"
".ent strcat\n"
"strcat:\n"
"    addiu   $29, $29, -0x20\n"
"    sq      $16, 0($29)\n"
"    move    $16, $4\n"
"    andi    $2, $16, 7\n"
"    bnez    $2, $Lbytes\n"
"     sq     $31, 0x10($29)\n"
"    andi    $2, $16, 0xf\n"
    LOAD_BYTE_ONES("$3")
    LOAD_BYTE_HIGHS("$4")
"    bnez    $2, $Ldouble\n"
"     ld     $6, 0($16)\n"
"    lq      $2, 0($16)\n"
"    pcpyld  $7, $3, $3\n"
"    pcpyld  $8, $4, $4\n"
"    psubb   $3, $2, $7\n"
"    pnor    $2, $0, $2\n"
"    pand    $3, $3, $2\n"
"    pand    $3, $3, $8\n"
"    pcpyud  $2, $3, $3\n"
"    or      $3, $2, $3\n"
"    bnez    $3, $Lbytes\n"
"     move   $4, $16\n"
"    addiu   $6, $4, 0x10\n"

    /* Scan quadwords */
"$Lquads:\n"
"    lq      $2, 0($6)\n"
"    pnor    $3, $0, $2\n"
"    psubb   $2, $2, $7\n"
"    pand    $2, $2, $3\n"
"    pand    $2, $2, $8\n"
"    pcpyud  $3, $2, $2\n"
"    or      $2, $2, $3\n"
"    beql    $2, $0, $Lquads\n"
"     addiu  $6, $6, 0x10\n"
"    b       $Lbytes\n"
"     move   $4, $6\n"

    /* Doubleword path */
"$Ldouble:\n"
"    move    $7, $3\n"
"    move    $8, $4\n"
"    dsubu   $3, $6, $3\n"
"    nor     $2, $0, $6\n"
"    and     $3, $3, $2\n"
"    and     $3, $3, $4\n"
"    bnez    $3, $Lbytes\n"
"     move   $4, $16\n"
"    addiu   $6, $16, 8\n"

    /* Scan doublewords */
"$Ldoubles:\n"
"    ld      $2, 0($6)\n"
"    nor     $3, $0, $2\n"
"    dsubu   $2, $2, $7\n"
"    and     $2, $2, $3\n"
"    and     $2, $2, $8\n"
"    beql    $2, $0, $Ldoubles\n"
"     addiu  $6, $6, 8\n"
"    move    $4, $6\n"

    /* Locate the NUL byte */
"$Lbytes:\n"
"    lb      $2, 0($4)\n"
"    nop\n"
"    nop\n"
"    nop\n"
"    nop\n"
"    bnel    $2, $0, $Lbytes\n"
"     addiu  $4, $4, 1\n"

    /* Copy onto the old terminator */
"    jal     strcpy\n"
"     nop\n"
"    move    $2, $16\n"
"    lq      $31, 0x10($29)\n"
"    lq      $16, 0($29)\n"
"    jr      $31\n"
"     addiu  $29, $29, 0x20\n"
".end strcat\n"
".set reorder\n"
);
