#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int n, char *str[])
{
    struct sockaddr_in receiverAddr, senderAddr;

    int cap = atoi(str[4]);
    unsigned char M1[28 + cap];

    *(int *)(M1 + 0) = atoi(str[1]);
    *(FILE **)(M1 + 4) = fopen(str[3], "wb");
    if (*(FILE **)(M1 + 4) == NULL)
    {
        perror("fopen failed");
        exit(EXIT_FAILURE);
    }
    if ((*(int *)(M1 + 12) = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket system call failed");
        exit(EXIT_FAILURE);
    }

    *(int *)(M1 + 16) = atoi(str[2]);

    memset(&receiverAddr, 0, sizeof(receiverAddr));
    memset(&senderAddr, 0, sizeof(senderAddr));
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_addr.s_addr = INADDR_ANY;
    receiverAddr.sin_port = htons(*(int *)(M1 + 16));
    if (bind(*(int *)(M1 + 12),(const struct sockaddr *)&receiverAddr,sizeof(receiverAddr)) < 0)
    {
        perror("bind syscall failed");
        exit(EXIT_FAILURE);
    }

    *(int *)(M1 + 20) = cap;
    socklen_t len = sizeof(senderAddr);
    while (1)
    {
        *(int *)(M1 + 24) = recvfrom(*(int *)(M1 + 12), M1 + 28,*(int *)(M1 + 20), MSG_WAITALL,(struct sockaddr *)&senderAddr, &len);
        if (*(int *)(M1 + 24) > 0)
        {

                size_t written = fwrite(M1 + 28,1,*(int *)(M1 + 24),*(FILE **)(M1 + 4));
                fflush(*(FILE **)(M1 + 4));
        }
    }
    close(*(int *)(M1 + 12));
    fclose(*(FILE **)(M1 + 4));
    return 0;
}

