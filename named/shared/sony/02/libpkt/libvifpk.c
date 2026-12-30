/* libvifpk.c (.mdebug 112). */
#include "packet.h"

/* Complete the UNPACK count from the payload size and element bit length. */
void sceVif1PkCloseUpkCode(sceVif1Packet *packet)
{
    u_int *last = packet->pCurrent - 1;
    u_int *code = packet->pVifCode;
    u_int bits = (last - code) * VIF_WORD_BITS;
    *code += (packet->numlen & VIF_NUM_MASK) * (bits / (packet->numlen & VIF_LEN_MASK));
    packet->pVifCode = NULL;
}
