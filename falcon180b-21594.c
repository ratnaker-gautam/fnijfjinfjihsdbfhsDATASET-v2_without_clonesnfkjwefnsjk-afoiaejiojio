//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE  1
#define FALSE 0
#define PORT  8080
#define BACKLOG  5
#define MAX_LINE  1024

int main(int argc, char *argv[])
{
    int sd,newsock;
    struct sockaddr_in servaddr,cliaddr;
    char sendline[MAX_LINE],recvline[MAX_LINE];
    int slen = sizeof(servaddr);
    int clilen = sizeof(cliaddr);
    int n,i;

    sd = socket(AF_INET,SOCK_STREAM,0);

    if(sd < 0)
    {
        printf("socket failed");
        exit(0);
    }

    memset(&servaddr,0,slen);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if(bind(sd,(struct sockaddr*)&servaddr,slen) < 0)
    {
        printf("bind failed");
        exit(0);
    }

    if(listen(sd,BACKLOG) < 0)
    {
        printf("listen failed");
        exit(0);
    }

    while(TRUE)
    {
        newsock = accept(sd,(struct sockaddr*)&cliaddr,&clilen);

        if(newsock < 0)
        {
            printf("accept failed");
            exit(0);
        }

        printf("Connection accepted\n");

        send(newsock,"Welcome to the server\n",23,0);

        while(TRUE)
        {
            bzero(recvline,MAX_LINE);
            n = recv(newsock,recvline,MAX_LINE,0);

            if(n <= 0)
            {
                printf("Disconnected\n");
                close(newsock);
                break;
            }

            for(i=0;i<n;i++)
            {
                send(newsock,recvline[i],1,0);
            }
        }
    }

    close(sd);

    return 0;
}