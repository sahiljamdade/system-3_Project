#include <stdio.h>
#include "msg_type.h"

int main()
{
    struct capacity_msg c;
    struct pmsg p;
    struct gmsg g;
    struct ack_msg a;
    struct complete_msg cm;
    struct done_msg d;

    setCapacityFlag(&c.flag);
    setPmsgFlag(&p.flag);
    setGmsgFlag(&g.flag);
    setAckFlag(&a.flag);
    setCompleteFlag(&cm.flag);
    setDoneFlag(&d.flag);

    printf("capacity flag1 = %u\n", c.flag.flag1);
    printf("pmsg flag2 = %u\n", p.flag.flag2);
    printf("gmsg flag3 = %u\n", g.flag.flag3);
    printf("ack flag4 = %u\n", a.flag.flag4);
    printf("complete flag5 = %u\n", cm.flag.flag5);
    printf("done flag6 = %u\n", d.flag.flag6);

    return 0;
}
