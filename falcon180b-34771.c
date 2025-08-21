//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc,char *argv[])
{
    int listenfd,connfd;
    struct sockaddr_in servaddr,cliaddr;
    socklen_t clilen;
    char buffer[MAXLINE];
    int n;
    fd_set readfds;
    struct timeval tv;
    int maxfd;
    int i;
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 13\r\n\r\nHello, World!";

    if(argc!= 2)
    {
        fprintf(stderr,"Usage: %s <IP address>\n",argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET,SOCK_STREAM,0);
    if(listenfd == -1)
    {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr,sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if(bind(listenfd,(struct sockaddr*)&servaddr,sizeof(servaddr)) == -1)
    {
        perror("bind");
        exit(1);
    }

    if(listen(listenfd,BACKLOG) == -1)
    {
        perror("listen");
        exit(1);
    }

    FD_ZERO(&readfds);
    FD_SET(listenfd,&readfds);
    maxfd = listenfd;

    while(TRUE)
    {
        tv.tv_sec = 10;
        tv.tv_usec = 0;

        if(select(maxfd+1,&readfds,NULL,NULL,&tv) == -1)
        {
            perror("select");
            exit(1);
        }

        for(i=0;i<=maxfd;i++)
        {
            if(FD_ISSET(i,&readfds))
            {
                if(i == listenfd)
                {
                    clilen = sizeof(cliaddr);
                    connfd = accept(listenfd,(struct sockaddr*)&cliaddr,&clilen);
                    if(connfd == -1)
                    {
                        perror("accept");
                        exit(1);
                    }
                    FD_SET(connfd,&readfds);
                    if(connfd > maxfd)
                        maxfd = connfd;
                }
                else
                {
                    n = recv(i,buffer,MAXLINE,0);
                    if(n == 0)
                    {
                        close(i);
                        FD_CLR(i,&readfds);
                    }
                    else if(n == -1)
                    {
                        perror("recv");
                        exit(1);
                    }
                    else
                    {
                        send(i,message,strlen(message),0);
                        close(i);
                        FD_CLR(i,&readfds);
                    }
                }
            }
        }
    }

    return 0;
}