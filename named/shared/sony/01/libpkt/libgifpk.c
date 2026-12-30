/* libgifpk.c, identified by the executable's .mdebug file record. */
#include "libpkt.h"

/* Append n 64-bit GS values and advance the packet's 32-bit word cursor. */
void sceGifPkAddGsDataN(sceGifPacket *packet, u_long *data, u_int n)
{
    u_long *current = (u_long *)packet->pCurrent;

    while (n--) {
        *current++ = *data++;
    }
    packet->pCurrent = (u_int *)current;
}
