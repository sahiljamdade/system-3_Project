#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFLEN 1024
#define REMOTEPORT 9876
void send_bits(FILE *ptr, char *buffer, size_t *bytes)
{
    if(ptr == NULL) return;
    *bytes = fread(buffer,1,1024,ptr); 
}


int main()
{
  
  FILE *src;
  src = fopen("sahil.txt","rb");
  size_t bytes;

  int sockfd;
  char buffer[BUFLEN];
//  char *messageStr = "a very important Good Morning message with 100s of emojis!!!";
  struct sockaddr_in   receiverAddr;
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  memset(&receiverAddr, 0, sizeof(receiverAddr));
  receiverAddr.sin_family = AF_INET;
  receiverAddr.sin_port = htons(REMOTEPORT);
  receiverAddr.sin_addr.s_addr = INADDR_ANY;
  while(1)
  {
  
  memset(buffer, 0, BUFLEN); 
  send_bits(src, buffer, &bytes);
  if(bytes == 0) break;

  sendto(sockfd, (const char *)buffer, bytes, 0, (const struct sockaddr *) &receiverAddr, sizeof(receiverAddr));
  printf("message sent.....\n");

  //close(sockfd);
  sleep(5);

  }
  fclose(src);
  close(sockfd);
  return 0;
}

