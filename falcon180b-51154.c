//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0
#define BUFF_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen, clientlen;
    char buffer[BUFF_SIZE];
    struct sockaddr_in serveraddr, clientaddr;
    int opt = TRUE;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == 0)
    {
        printf("\n Socket creation failed \n");
        exit(0);
    }

    setsockopt(sockfd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    if(bind(sockfd,(struct sockaddr *)&serveraddr,sizeof(serveraddr))<0)
    {
        printf("\n Bind failed \n");
        exit(0);
    }

    listen(sockfd, BACKLOG);
    printf("\n Server is listening on port %d \n", PORT);

    while(TRUE)
    {
        addrlen = sizeof(clientaddr);
        newsockfd = accept(sockfd,(struct sockaddr *)&clientaddr,&addrlen);
        if(newsockfd < 0)
        {
            printf("\n Accept failed \n");
            exit(0);
        }

        printf("\n Connection accepted \n");

        while(TRUE)
        {
            memset(buffer,0,BUFF_SIZE);
            bzero(buffer,BUFF_SIZE);

            if(recv(newsockfd,buffer,BUFF_SIZE,0)<=0)
            {
                printf("\n Recv failed \n");
                exit(0);
            }

            printf("\n Message received : %s \n", buffer);

            if(strcmp(buffer,"bye")==0)
            {
                printf("\n Closing connection \n");
                break;
            }

            send(newsockfd,buffer,strlen(buffer),0);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}