#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFLEN 1024
void errorFile(char *sysid, char *message)
{
    char path[100];
    FILE *fp;

    sprintf(path, "%s/eb", sysid);
    fp = fopen(path, "ab");
    if(fp != NULL)
    {
        fwrite("BRAIN: ", 1, 7, fp);
        fwrite(message, 1, strlen(message), fp);
        fwrite("\n", 1, 1, fp);
        fclose(fp);
    }
}

int main(int argc, char *argv[])
{
    char *sysid;

    char ubPath[100];
    char bmPath[100];
    char buffer[BUFLEN];
    FILE *ub;
    FILE *bm;
    long position;
    long size;

    size_t n;

    if(argc != 2)
    {
        return 1;
    }
    sysid = argv[1];
    sprintf(ubPath, "%s/ub", sysid);
    sprintf(bmPath, "%s/bm", sysid);

    ub = fopen(ubPath, "rb");
    if(ub == NULL)
    {
        errorFile(sysid, "Cannot open ub");
        return 1;
    }

    fseek(ub, 0, SEEK_END);
    position = ftell(ub);
    fclose(ub);
    while(1)
    {
        ub = fopen(ubPath, "rb");
        if(ub != NULL)
        {
            fseek(ub, 0, SEEK_END);

            size = ftell(ub);

            if(size > position)
            {
                fseek(ub, position, SEEK_SET);
                bm = fopen(bmPath, "ab");
                if(bm != NULL)
                {
                    while(position < size)
                    {
                        n = fread(buffer, 1, BUFLEN, ub);
                        if(n > 0)
                        {
                            fwrite(buffer, 1, n, bm);
                            position = position + n;
                        }
                        else
                        {
                            position = size;
                        }
                    }
                    fclose(bm);
                }
                else
                {
                    errorFile(sysid, "Cannot open bm");
                    position = size;
                }
            }
            fclose(ub);
        }
        else
        {
            errorFile(sysid, "Cannot open ub");
        }
        sleep(1);
    }
    return 0;
}
