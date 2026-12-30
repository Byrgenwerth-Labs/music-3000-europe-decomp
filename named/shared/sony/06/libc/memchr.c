/* memchr.c - C wrapper for the R5900 memchr.S assembly routine.
 * Filename is a guess from the related .mdebug record in sony/09.
 * This version builds the lane masks differently and has a longer byte loop. */

/* Return the first occurrence of (unsigned char)c, or NULL if absent.
 * a0 = buffer, a1 = byte, a2 = remaining count, a3 = aligned cursor. */
__asm__(
".text\n"
".set push\n"
".set noreorder\n"
".globl memchr\n"
".ent memchr\n"
"memchr:\n"
/* Only aligned runs of at least one quadword use the packed path. */
"    sltiu    $2, $6, 0x10\n"
"    bnez     $2, $Ltail\n"
"    andi     $5, $5, 0xff\n"
"    andi     $2, $4, 0xf\n"
"    bnez     $2, $Ltail\n"
"    move     $7, $4\n"
/* Six 0x80 bytes shifted left by 9 give six 0x01 bytes
 * and leave room for the low pair of ones. */
"    dsll     $3, $5, 8\n"
"    ori      $2, $0, 0x8080\n"
"    .rept 2\n"
"    dsll     $2, $2, 16\n"
"    ori      $2, $2, 0x8080\n"
"    .endr\n"
"    dsll     $2, $2, 9\n"
"    ori      $2, $2, 0x0101\n"
"    daddu    $10, $3, $5\n"
"    ori      $3, $0, 0x8080\n"
"    .rept 3\n"
"    dsll     $3, $3, 16\n"
"    ori      $3, $3, 0x8080\n"
"    .endr\n"
/* Broadcast the two-byte key and high-bit mask across the quadword. */
"    pcpyh    $8, $10\n"
"    pcpyld   $9, $8, $8\n"
"    move     $4, $2\n"
"    pcpyld   $8, $3, $3\n"
/* XOR the key, then detect zero lanes with (x - 1) & ~x & 0x80. */
"$Lquad:\n"
"    lq       $2, 0x0($7)\n"
"    pxor     $2, $2, $9\n"
"    pcpyld   $10, $4, $4\n"
"    pnor     $3, $0, $2\n"
"    psubb    $2, $2, $10\n"
"    pand     $2, $2, $3\n"
"    pand     $2, $2, $8\n"
/* pcpyud puts the upper eight test bytes in the low half of $3.
 * The upper half of $3 is ignored by the scalar or. */
"    pcpyud   $3, $2, $9\n"
"    or       $2, $2, $3\n"
"    bnel     $2, $0, $Ltail\n"
"    move     $4, $7\n"
/* Advance only if no lane matched. */
"    addiu    $6, $6, -0x10\n"
"    sltiu    $2, $6, 0x10\n"
"    beqz     $2, $Lquad\n"
"    addiu    $7, $7, 0x10\n"
"    move     $4, $7\n"
/* Resolve the first hit or scan an unaligned / short tail bytewise. */
"$Ltail:\n"
"    lui      $2, 0xffff\n"
"    addiu    $6, $6, -1\n"
"    ori      $2, $2, 0xffff\n"
"    beq      $6, $2, $Labsent\n"
"    nop\n"
"    lui      $3, 0xffff\n"
"    ori      $3, $3, 0xffff\n"
"$Lbyte:\n"
"    lbu      $2, 0($4)\n"
"    beq      $2, $5, $Lfound\n"
"    addiu    $6, $6, -1\n"
/* Keep the short backward branch spaced as in the EE scalar loop. */
"    nop\n"
"    nop\n"
"    bne      $6, $3, $Lbyte\n"
"    addiu    $4, $4, 1\n"
"$Labsent:\n"
"    jr       $31\n"
"    move     $2, $0\n"
"$Lfound:\n"
"    jr       $31\n"
"    move     $2, $4\n"
".end memchr\n"
".set pop\n"
);
