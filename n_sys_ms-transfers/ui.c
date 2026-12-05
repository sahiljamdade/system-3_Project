#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAXMESSAGE 1024
#define MAXINPUT 100

struct System
{
    int id;
    int port;
};
struct System *systems;
int count;
int findSystem(int id)
{
    int i;
    int result;
    result = -1;
    for(i = 0; i < count; i++)
    {
        if(systems[i].id == id)
        {
            result = i;
        }
    }
    return result;
}
int readReq()
{
    FILE *fp;
    int i;
    fp = fopen("req", "r");

    if(fp == NULL)
    {
        return 0;
    }
    if(fscanf(fp, "%d", &count) != 1)
    {
        fclose(fp);
        return 0;
    }
    if(count <= 0)
    {
        fclose(fp);
        return 0;
    }

    systems = malloc(count * sizeof(struct System));
    if(systems == NULL)
    {
        fclose(fp);
        return 0;
    }
    for(i = 0; i < count; i++)
    {
        if(fscanf(fp,"%d %d",&systems[i].id,&systems[i].port) != 2)
        {
            free(systems);
            systems = NULL;
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

void showSystems()
{
    int i;
    printf("\nSystems:\n");
    for(i = 0; i < count; i++)
    {
        printf("%d\n", systems[i].id);
    }
}

void sendMessage()
{
    int sender;
    int receiver;
    int senderIndex;
    int receiverIndex;
    char input[MAXINPUT];
    char message[MAXMESSAGE];

    char path[100];

    FILE *fp;

    printf("\nSender: ");

    if(fgets(input, sizeof(input), stdin) != NULL)
    {
        sender = atoi(input);

        senderIndex = findSystem(sender);

        if(senderIndex == -1)
        {
            printf("Sender system does not exist\n");
        }
        else
        {
            printf("Receiver: ");

            if(fgets(input, sizeof(input), stdin) != NULL)
            {
                receiver = atoi(input);

                receiverIndex = findSystem(receiver);

                if(receiverIndex == -1)
                {
                    printf("Receiver system does not exist\n");
                }
                else
                {
                    printf("Message: ");

                    if(fgets(message,sizeof(message),stdin) != NULL)
                    {
                        message[strcspn(message, "\n")] = '\0';

                        if(strlen(message) > 0)
                        {
                            sprintf(path, "%d/ub", sender);

                            fp = fopen(path, "ab");

                            if(fp != NULL)
                            {
                                fprintf(fp,"%d %s\n",systems[receiverIndex].port,message);
                                fclose(fp);
                                printf("Message stored\n");
                            }
                            else
                            {
                                printf("Cannot open ub\n");
                            }
                        }
                        else
                        {
                            printf("Message cannot be empty\n");
                        }
                    }
                    else
                    {
                        printf("Cannot read message\n");
                    }
                }
            }
            else
            {
                printf("Cannot read receiver\n");
            }
        }
    }
    else
    {
        printf("Cannot read sender\n");
    }
}

void stopSystems()
{
    FILE *fp;
    int pid;
    fp = fopen("pids", "r");
    if(fp != NULL)
    {
        while(fscanf(fp, "%d", &pid) == 1)
        {
            if(pid > 0)
            {
                kill(pid, SIGTERM);
            }
        }

        fclose(fp);
        remove("pids");
        printf("All systems stopped\n");
    }
    else
    {
        printf("PID file not found\n");
    }
}

int main()
{
    int choice;
    int running;
    char input[MAXINPUT];
    running = 1;

    if(readReq() == 0)
    {
        printf("Cannot read req\n");

        return 1;
    }

    while(running == 1)
    {
        printf("\n");
        printf("====================\n");
        printf("       SYSTEM UI\n");
        printf("====================\n");

        showSystems();

        printf("\n");
        printf("1. Send message\n");
        printf("2. Stop\n");
        printf("3. Send File \n");

        printf("\nChoice: ");

        if(fgets(input, sizeof(input), stdin) != NULL)
        {
            choice = atoi(input);

            if(choice == 1)
            {
                sendMessage();
            }
            else if(choice == 2)
            {
                stopSystems();

                running = 0;
            }
            else if(choice == 3)
            {   
            }
            else
            {
                printf("Invalid choice\n");
            }
        }
        else
        {
            printf("Cannot read choice\n");
            running = 0;
        }
    }

    free(systems);

    return 0;
}
