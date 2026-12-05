
// to parse and get info from req file

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//for m1
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "system.h"

// to convert size kB, mB and gB to number
long convertCapacity(char *capacity)
{
    long value;
    int length;

    value = atol(capacity);
    length = strlen(capacity);

    if(capacity[length - 2] == 'k' || capacity[length - 2] == 'K')
    {
        return value * 1024;
    }

    if(capacity[length - 2] == 'm' || capacity[length - 2] == 'M')
    {
        return value * 1024 * 1024;
    }

    if(capacity[length - 2] == 'g' || capacity[length - 2] == 'G')
    {
        return value * 1024 * 1024 * 1024;
    }

    return value;
}

// naive way to set offsets for brain, mouth and ear
// to operate on m1
void calculateM1(struct system_info *system)
{
    system->brain_size = system->m1_cap / 4;
    system->mouth_size = system->m1_cap / 4;
    system->ear_size = system->m1_cap / 2;

    system->brain_offset = 0;

    system->mouth_offset = system->brain_offset + system->brain_size;

    system->ear_offset = system->mouth_offset + system->mouth_size;
}

// to store system info in system struct
int readSystemInfo(char *filename, struct system_info systems[], int max)
{
    FILE *fp;

    char m1[20];
    char m2[20];

    int n;
    int i;

    fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("Cannot open req\n");
        return -1;
    }

    fscanf(fp, "%d", &n);

    if(n > max)
    {
        fclose(fp);
        return -1;
    }

    for(i = 0; i < n; i++)
    {
        fscanf(fp, "%d %d %s %s", &systems[i].sysid,&systems[i].port,m1,m2);

        systems[i].m1_cap = convertCapacity(m1);
        systems[i].m2_cap = convertCapacity(m2);

        calculateM1(&systems[i]);
    }

    fclose(fp);

    return n;
}

int createM1(struct system_info *system)
{
    char path[100];
    int fd;

    sprintf(path, "%d/m1", system->sysid);

    fd = open(path, O_CREAT | O_RDWR, 0666);

    if(fd == -1)
    {
        perror("open m1");
        return -1;
    }

    if(ftruncate(fd, system->m1_cap) == -1)
    {
        perror("ftruncate m1");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}int openM1(struct system_info *system,
           struct m1_info *m1)
{
    char path[100];

    sprintf(path, "%d/m1", system->sysid);

    m1->fd = open(path, O_RDWR);

    if(m1->fd == -1)
    {
        perror("open m1");
        return -1;
    }

    m1->total_size = system->m1_cap;

    m1->address = mmap(NULL,
                       m1->total_size,
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED,
                       m1->fd,
                       0);

    if(m1->address == MAP_FAILED)
    {
        perror("mmap");
        close(m1->fd);
        return -1;
    }

    m1->brain_offset = system->brain_offset;
    m1->brain_size = system->brain_size;

    m1->mouth_offset = system->mouth_offset;
    m1->mouth_size = system->mouth_size;

    m1->ear_offset = system->ear_offset;
    m1->ear_size = system->ear_size;

    return 0;
}
// for now removes the mapping from that process and closes its file descriptor. does not delete m1
// but we want to flush everything once system terminates or restart.???
void closeM1(struct m1_info *m1)
{
    munmap(m1->address, m1->total_size);

    close(m1->fd);
}

//to launch systems and create m1 for each system
int createSystem(struct system_info *system)
{
    if(createM1(system) == -1)
    {
        return -1;
    }

    return 0;
}

int openM2(struct system_info *system,
           struct m2_info *m2)
{
    char path[100];

    sprintf(path, "%d/m2", system->sysid);

    m2->fd = open(path, O_RDWR);

    if(m2->fd == -1)
    {
        perror("open m2");
        return -1;
    }

    m2->total_size = system->m2_cap;

    return 0;
}

void closeM2(struct m2_info *m2)
{
    close(m2->fd);
}
