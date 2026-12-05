#ifndef MSG_TYPE_H
#define MSG_TYPE_H

#define MSG_SIZE 128

struct flag
{
    unsigned int flag1 : 3;
    unsigned int flag2 : 3;
    unsigned int flag3 : 3;
    unsigned int flag4 : 3;
    unsigned int flag5 : 3;
    unsigned int flag6 : 3;
    unsigned int flag7 : 3;
    unsigned int flag8 : 3;
};

struct capacity_msg
{
    int sysid;
    struct flag flag;
    int ear_cap;
    int mouth_cap;
};

struct pmsg
{
    int sysid;
    struct flag flag;
    int msgid;
    int chunksize;
};

struct gmsg
{
    int sysid;
    struct flag flag;
    int msgid;
    int chunkid;
    char msg[MSG_SIZE];
};

struct ack_msg
{
    int sysid;
    struct flag flag;
    int msgid;
    int chunkid;
};

struct complete_msg
{
    int sysid;
    struct flag flag;
    int msgid;
};

struct done_msg
{
    int sysid;
    struct flag flag;
    int msgid;
};

void setCapacityFlag(struct flag *f);
void setPmsgFlag(struct flag *f);
void setGmsgFlag(struct flag *f);
void setAckFlag(struct flag *f);
void setCompleteFlag(struct flag *f);
void setDoneFlag(struct flag *f);

#endif
