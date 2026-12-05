#include "msg_type.h"

void setCapacityFlag(struct flag *f)
{
    f->flag1 = 0;
}

void setPmsgFlag(struct flag *f)
{
    f->flag2 = 1;
}

void setGmsgFlag(struct flag *f)
{
    f->flag3 = 2;
}

void setAckFlag(struct flag *f)
{
    f->flag4 = 3;
}

void setCompleteFlag(struct flag *f)
{
    f->flag5 = 4;
}

void setDoneFlag(struct flag *f)
{
    f->flag6 = 5;
}
