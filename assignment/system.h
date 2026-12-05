#ifndef SYSTEM_H
#define SYSTEM_H

struct system_info
{
    int sysid;
    int port;

    long m1_cap;
    long m2_cap;

    long brain_offset;
    long brain_size;

    long mouth_offset;
    long mouth_size;

    long ear_offset;
    long ear_size;
};

struct m1_info
{
    int fd;
    void *address;

    long total_size;

    long brain_offset;
    long brain_size;

    long mouth_offset;
    long mouth_size;

    long ear_offset;
    long ear_size;
};

struct m2_info
{
    int fd;
    long total_size;
};

long convertCapacity(char *capacity);

void calculateM1(struct system_info *system);

int readSystemInfo(char *filename, struct system_info systems[], int max);

int createM1(struct system_info *system);

int openM1(struct system_info *system,struct m1_info *m1);

void closeM1(struct m1_info *m1);

// to use functions from system.c to eventually launch the systems
int createSystem(struct system_info *system);

// for m2
int openM2(struct system_info *system, struct m2_info *m2);

void closeM2(struct m2_info *m2);

#endif
