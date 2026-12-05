#include <stdio.h>

#include "system.h"

int main()
{
    struct system_info systems[100];

    int n;
    int i;

    n = readSystemInfo("req", systems, 100);
    if(n == -1)
    {
        return 1;
    }
    for(i = 0; i < n; i++)
    {
        if(createSystem(&systems[i]) == -1)
        {
            printf("Could not create System %d\n",
                   systems[i].sysid);

            return 1;
        }
        printf("System %d initialized\n",
               systems[i].sysid);
    }

    return 0;
}
