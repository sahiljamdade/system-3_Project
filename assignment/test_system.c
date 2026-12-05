#include <stdio.h>

#include "system.h"

int main()
{
    struct system_info systems[10];

    int n;
    int i;

    n = readSystemInfo("req", systems, 10);

    if(n == -1)
    {
        return 1;
    }

    printf("Number of systems: %d\n\n", n);

    for(i = 0; i < n; i++)
    {
        printf("System %d\n", systems[i].sysid);

        printf("Port: %d\n", systems[i].port);

        printf("M1 capacity: %ld bytes\n",
               systems[i].m1_cap);

        printf("M2 capacity: %ld bytes\n",
               systems[i].m2_cap);

        printf("\nM1 allocation:\n");

        printf("Brain  : offset = %ld, size = %ld\n",
               systems[i].brain_offset,
               systems[i].brain_size);

        printf("Mouth  : offset = %ld, size = %ld\n",
               systems[i].mouth_offset,
               systems[i].mouth_size);

        printf("Ear    : offset = %ld, size = %ld\n",
               systems[i].ear_offset,
               systems[i].ear_size);

        createM1(&systems[i]);
        createM2(&systems[i]);

        printf("\n");
    }

    return 0;
}
