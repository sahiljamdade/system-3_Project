#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFLEN 1024
void errorFile(char *sysid, char *message)
{
    char path[100];
    FILE *fp;

    sprintf(path, "%s/eb", sysid);

    fp = fopen(path, "a");
    if(fp != NULL)
    {
        fwrite("EAR: ", 1, 5, fp);
        fwrite(message, 1, strlen(message), fp);
        fwrite("\n", 1, 1, fp);
        fclose(fp);
    }
}
int main(int argc, char *argv[])
{
    int sockfd;
    int port;
    int n;
    char *sysid;
    char path[100];
    char buffer[BUFLEN];

    FILE *fp;
    struct sockaddr_in receiverAddr;
    struct sockaddr_in senderAddr;

    socklen_t len;
    if(argc != 3)
    {
        return 1;
    }

    sysid = argv[1];
    port = atoi(argv[2]);
    sprintf(path, "%s/eb", sysid);
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if(sockfd < 0)
    {
        errorFile(sysid, "Socket failed");
        return 1;
    }

    memset(&receiverAddr, 0, sizeof(receiverAddr));
    memset(&senderAddr, 0, sizeof(senderAddr));
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    receiverAddr.sin_port = htons(port);

    if(bind(sockfd,(struct sockaddr *)&receiverAddr,sizeof(receiverAddr)) < 0)
    {
        errorFile(sysid, "Bind failed");
        close(sockfd);
        return 1;
    }
    while(1)
    {
        len = sizeof(senderAddr);
        n = recvfrom(sockfd,buffer,BUFLEN,0,(struct sockaddr *)&senderAddr,&len);
        if(n >= 0)
        {
            fp = fopen(path, "ab");
            if(fp != NULL)
            {
                fwrite(buffer, 1, n, fp);
                fwrite("\n", 1, 1, fp);
                fclose(fp);
            }
            else
            {
                errorFile(sysid, "Cannot open eb");
            }
        }
        else
        {
            errorFile(sysid, "recvfrom failed");
        }
    }
    close(sockfd);
    return 0;
}
