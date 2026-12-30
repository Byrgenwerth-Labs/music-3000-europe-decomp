/* Header name is ours. Packet interfaces from the game's types.h and library.h. */
#ifndef LIBPKT_H
#define LIBPKT_H

#include "ee_types.h"

typedef struct {
    u_int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    u_int *pVifCode;
    u_int numlen;
    u_long *pGifTag;
    u_int pad12;
    u_int pad13;
} sceVif1Packet;

typedef struct {
    u_int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    u_long *pGifTag;
} sceGifPacket;

void sceVif1PkAddUpkData32N(sceVif1Packet *packet, u_int *data, u_int n);
void sceGifPkAddGsDataN(sceGifPacket *packet, u_long *data, u_int n);

#endif
