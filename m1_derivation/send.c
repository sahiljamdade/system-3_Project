#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

void load(unsigned char *M1)
{
    fread(M1 + 16, 4, 1, *(FILE **)(M1 + 4));
    fread(M1 + 20, 4, 1, *(FILE **)(M1 + 4));
    fread(M1 + 24, *(int *)(M1 + 20), 1, *(FILE **)(M1 + 4));
}

int main(int n, char *str[])
{
    struct sockaddr_in receiverAddr;
    int cap = atoi(str[2]);
    unsigned char M1[24 + cap];

    *(int *)(M1 + 0) = atoi(str[1]);
    *(FILE **)(M1 + 4) = fopen(str[3], "rb");

    if (*(FILE **)(M1 + 4) == NULL)
    {
        perror("fopen failed");
        exit(EXIT_FAILURE);
    }

    if ((*(int *)(M1 + 12) = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        if (feof(*(FILE **)(M1 + 4)) == 0)
        {
            load(M1);
            memset(&receiverAddr, 0, sizeof(receiverAddr));
            receiverAddr.sin_family = AF_INET;
            receiverAddr.sin_port = htons(*(int *)(M1 + 16));
            receiverAddr.sin_addr.s_addr = INADDR_ANY;
            sendto(*(int *)(M1 + 12),M1 + 24,*(int *)(M1 + 20),0,(const struct sockaddr *)&receiverAddr,sizeof(receiverAddr)
            );
        }
    }

    close(*(int *)(M1 + 12));
    fclose(*(FILE **)(M1 + 4));

    return 0;
}

