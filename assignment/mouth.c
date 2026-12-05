#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#include "system.h"

int running = 1;

void stopMouth(int signal)
{
    running = 0;
}

int main(int argc, char *argv[])
{
    struct system_info systems[100];

    struct m1_info m1;
    struct m2_info m2;

    int n;
    int sysid;
    int i;

    if(argc != 2)
    {
        printf("Usage: ./mouth <sysid>\n");
        return 1;
    }

    sysid = atoi(argv[1]);

    n = readSystemInfo("req", systems, 100);

    if(n == -1)
    {
        return 1;
    }

    for(i = 0; i < n; i++)
    {
        if(systems[i].sysid == sysid)
        {
            break;
        }
    }

    if(i == n)
    {
        printf("System %d not found in req\n", sysid);
        return 1;
    }

    if(openM1(&systems[i], &m1) == -1)
    {
        return 1;
    }

    if(openM2(&systems[i], &m2) == -1)
    {
        closeM1(&m1);
        return 1;
    }

    signal(SIGTERM, stopMouth);

    printf("Mouth started for System %d\n", sysid);

    printf("Mouth M1 offset : %ld\n",
           m1.mouth_offset);

    printf("Mouth M1 size : %ld\n",
           m1.mouth_size);

    printf("M2 capacity : %ld\n",
           m2.total_size);

    while(running)
    {
        /*
           Mouth work will be added here.
        */

        sleep(1);
    }

    printf("Mouth stopped for System %d\n", sysid);

    closeM2(&m2);
    closeM1(&m1);

    return 0;
}
