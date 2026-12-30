/* libvifpk.c, identified by the executable's .mdebug file record. */
#include "libpkt.h"

/* Append n words of UNPACK data to a VIF1 packet. */
void sceVif1PkAddUpkData32N(sceVif1Packet *packet, u_int *data, u_int n)
{
    while (n--) {
        *packet->pCurrent++ = *data++;
    }
}
