//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: retro
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<sys/time.h>

#define PORT 8080
#define MAX 100

int main()
{
    int sockfd,newsockfd,portno,cli_len,i,j;
    char buffer[MAX];
    struct sockaddr_in serv_addr,cli_addr;

    sockfd=socket(AF_INET,SOCK_STREAM,0);

    if(sockfd<0)
    {
        printf("\nSocket creation failed");
        exit(0);
    }

    bzero(&serv_addr,sizeof(serv_addr));

    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(PORT);

    if(bind(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0)
    {
        printf("\nBind failed");
        exit(0);
    }

    listen(sockfd,5);

    printf("\nServer is listening...");

    cli_len=sizeof(cli_addr);

    while(1)
    {
        newsockfd=accept(sockfd,(struct sockaddr*)&cli_addr,&cli_len);

        if(newsockfd<0)
        {
            printf("\nConnection failed");
        }

        else
        {
            printf("\nConnection established with client IP : %s and port : %d",inet_ntoa(cli_addr.sin_addr),ntohs(cli_addr.sin_port));

            for(i=0;i<5;i++)
            {
                send(newsockfd,"Welcome to the server",21,0);
                usleep(500000);
            }

            while(1)
            {
                bzero(buffer,sizeof(buffer));

                if(recv(newsockfd,buffer,MAX,0)<0)
                {
                    printf("\nData not received from client");
                    exit(0);
                }

                else
                {
                    printf("\nData received from client : %s",buffer);

                    for(j=0;j<5;j++)
                    {
                        send(newsockfd,"Data received successfully",26,0);
                        usleep(500000);
                    }
                }
            }
        }
    }
}