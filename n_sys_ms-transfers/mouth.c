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
    fp = fopen(path, "ab");
    if(fp != NULL)
    {
        fwrite("MOUTH: ", 1, 7, fp);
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
    char *space;
    char *message;
    FILE *bm;
    long position;
    long size;
    size_t readBytes;

    struct sockaddr_in receiverAddr;

    if(argc != 2)
    {
        return 1;
    }
    sysid = argv[1];
    sprintf(path, "%s/bm", sysid);
    position = 0;

    while(1)
    {
        bm = fopen(path, "rb");
        if(bm != NULL)
        {
            fseek(bm, 0, SEEK_END);
            size = ftell(bm);

            if(size > position)
            {
                fseek(bm, position, SEEK_SET);

                while(position < size)
                {
                    readBytes = fread(buffer, 1, BUFLEN - 1, bm);

                    if(readBytes > 0)
                    {
                        buffer[readBytes] = '\0';

                        space = strchr(buffer, ' ');

                        if(space != NULL)
                        {
                            *space = '\0';

                            port = atoi(buffer);

                            message = space + 1;

                            if(strlen(message) > 0)
                            {
                                if(message[strlen(message) - 1] == '\n')
                                {
                                    message[strlen(message) - 1] = '\0';
                                }

                                sockfd = socket(AF_INET,SOCK_DGRAM,0);

                                if(sockfd >= 0)
                                {
                                    memset(&receiverAddr,0,sizeof(receiverAddr));

                                    receiverAddr.sin_family = AF_INET;

                                    receiverAddr.sin_port = htons(port);

                                    receiverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

                                    n = sendto(sockfd,message,strlen(message),0,(struct sockaddr *)&receiverAddr,sizeof(receiverAddr));

                                    if(n < 0)
                                    {
                                        errorFile(sysid,"sendto failed");
                                    }
                                    close(sockfd);
                                }
                                else
                                {
                                    errorFile(sysid,"Socket failed");
                                }
                            }
                        }
                        else
                        {
                            errorFile(sysid, "Invalid bm data");
                        }
                        position = position + readBytes;
                    }
                    else
                    {
                        position = size;
                    }
                }
            }

            fclose(bm);
        }
        else
        {
            errorFile(sysid, "Cannot open bm");
        }

        sleep(1);
    }
    return 0;
}
