/* newlib libc/machine/r5900/strcmp.S (guess from the SLES_501.82 debug records).
 * The original uses R5900 assembly, wrapped here for fm.py. */
#include "strscan.h"

/* Compare a0 and a1, returning the first unsigned byte difference. */
__asm__(
".text\n"
".set noreorder\n"
".globl strcmp\n"
".ent strcmp\n"
"strcmp:\n"
"    or      $8, $4, $5\n"
"    andi    $2, $8, 7\n"
"    bnel    $2, $0, $Ltest\n"
"     lb     $2, 0($4)\n"
"    andi    $9, $8, 0xf\n"
    LOAD_BYTE_ONES("$7")
    LOAD_BYTE_HIGHS("$6")
"    bnez    $9, $Ldouble\n"
"     ld     $2, 0($5)\n"
"    lq      $3, 0($4)\n"
"    pcpyld  $8, $7, $7\n"
"    lq      $2, 0($5)\n"
"    pcpyld  $10, $6, $6\n"
"    psubw   $7, $2, $3\n"
"    pcpyud  $6, $7, $4\n"
"    or      $3, $6, $7\n"
"    bnel    $3, $0, $Ltest\n"
"     lb     $2, 0($4)\n"
"    lq      $2, 0($4)\n"
"    pnor    $3, $0, $2\n"

    /* Check equal quadword for NUL */
"$Lquad_nul:\n"
"    psubb   $2, $2, $8\n"
"    pand    $2, $2, $3\n"
"    pand    $2, $2, $10\n"
"    pcpyud  $3, $2, $4\n"
"    or      $6, $3, $2\n"
"    beqz    $6, $Lquads\n"
"     addiu  $4, $4, 0x10\n"
"    jr      $31\n"
"     move   $2, $0\n"

    /* Compare next quadword */
"$Lquads:\n"
"    addiu   $5, $5, 0x10\n"
"    lq      $2, 0($4)\n"
"    lq      $3, 0($5)\n"
"    psubw   $7, $2, $3\n"
"    pcpyud  $6, $7, $4\n"
"    or      $9, $6, $7\n"
"    beql    $9, $0, $Lquad_nul\n"
"     pnor   $3, $0, $2\n"
"    b       $Ltest\n"
"     lb     $2, 0($4)\n"

    /* Doubleword path */
"$Ldouble:\n"
"    ld      $3, 0($4)\n"
"    bnel    $3, $2, $Ltest\n"
"     lb     $2, 0($4)\n"
"    ld      $2, 0($4)\n"
"    nor     $8, $0, $2\n"

    /* Check equal doubleword for NUL */
"$Ldouble_nul:\n"
"    dsubu   $2, $2, $7\n"
"    and     $2, $2, $8\n"
"    and     $2, $2, $6\n"
"    beqz    $2, $Ldoubles\n"
"     addiu  $4, $4, 8\n"
"    jr      $31\n"
"     move   $2, $0\n"

    /* Compare next doubleword */
"$Ldoubles:\n"
"    addiu   $5, $5, 8\n"
"    ld      $2, 0($4)\n"
"    ld      $3, 0($5)\n"
"    beql    $3, $2, $Ldouble_nul\n"
"     nor    $8, $0, $2\n"
"    b       $Ltest\n"
"     lb     $2, 0($4)\n"

    /* Compare individual bytes */
"$Lbytes:\n"
"    sll     $2, $3, 0x18\n"
"    lb      $3, 0($5)\n"
"    sra     $2, $2, 0x18\n"
"    bnel    $2, $3, $Ldifference\n"
"     lbu    $3, 0($4)\n"
"    addiu   $4, $4, 1\n"
"    addiu   $5, $5, 1\n"
"    lb      $2, 0($4)\n"

    /* Test the first string for NUL */
"$Ltest:\n"
"    bnez    $2, $Lbytes\n"
"     lbu    $3, 0($4)\n"

    /* Subtract unsigned bytes */
"$Ldifference:\n"
"    lbu     $2, 0($5)\n"
"    jr      $31\n"
"     subu   $2, $3, $2\n"
".end strcmp\n"
".set reorder\n"
);
