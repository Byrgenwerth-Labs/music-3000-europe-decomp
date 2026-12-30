/* newlib libc/machine/r5900/strcpy.S (guess from the SLES_501.82 debug records).
 * The original uses R5900 assembly, wrapped here for fm.py. */
#include "strscan.h"

/* Copy a1 through its NUL to a0. Save the destination in a3. */
__asm__(
".text\n"
".set noreorder\n"
".globl strcpy\n"
".ent strcpy\n"
"strcpy:\n"
"    move    $7, $4\n"
"    or      $8, $5, $7\n"
"    andi    $2, $8, 7\n"
"    bnez    $2, $Lbytes\n"
"     move   $3, $7\n"
"    andi    $2, $8, 0xf\n"
    LOAD_BYTE_ONES("$9")
    LOAD_BYTE_HIGHS("$4")
"    bnel    $2, $0, $Ldouble\n"
"     ld     $10, 0($5)\n"
"    pcpyld  $10, $9, $9\n"
"    lq      $9, 0($5)\n"
"    pcpyld  $8, $4, $4\n"
"    psubb   $2, $9, $10\n"
"    pnor    $3, $0, $9\n"
"    pand    $2, $2, $3\n"
"    pand    $2, $2, $8\n"
"    pcpyud  $4, $2, $9\n"
"    or      $3, $2, $4\n"
"    bnez    $3, $Lcursor\n"
"     move   $6, $7\n"

    /* Store complete quadwords */
"$Lquads:\n"
"    sq      $9, 0($6)\n"
"    addiu   $5, $5, 0x10\n"
"    lq      $9, 0($5)\n"
"    psubb   $2, $9, $10\n"
"    pnor    $3, $0, $9\n"
"    pand    $2, $2, $3\n"
"    pand    $2, $2, $8\n"
"    pcpyud  $4, $2, $9\n"
"    or      $3, $2, $4\n"
"    beqz    $3, $Lquads\n"
"     addiu  $6, $6, 0x10\n"
"    b       $Lbytes\n"
"     move   $3, $6\n"

    /* Doubleword path */
"$Ldouble:\n"
"    dsubu   $2, $10, $9\n"
"    nor     $3, $0, $10\n"
"    and     $2, $2, $3\n"
"    and     $2, $2, $4\n"
"    bnez    $2, $Lcursor\n"
"     move   $6, $7\n"

    /* Store complete doublewords */
"$Ldoubles:\n"
"    sd      $10, 0($6)\n"
"    addiu   $5, $5, 8\n"
"    ld      $10, 0($5)\n"
"    nor     $2, $0, $10\n"
"    dsubu   $3, $10, $9\n"
"    and     $3, $3, $2\n"
"    and     $3, $3, $4\n"
"    beqz    $3, $Ldoubles\n"
"     addiu  $6, $6, 8\n"

    /* Recover the destination cursor */
"$Lcursor:\n"
"    move    $3, $6\n"

    /* Copy the tail through NUL */
"$Lbytes:\n"
"    lbu     $2, 0($5)\n"
"    addiu   $5, $5, 1\n"
"    sb      $2, 0($3)\n"
"    sll     $2, $2, 0x18\n"
"    nop\n"
"    bnez    $2, $Lbytes\n"
"     addiu  $3, $3, 1\n"
"    jr      $31\n"
"     move   $2, $7\n"
".end strcpy\n"
".set reorder\n"
);
