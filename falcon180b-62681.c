//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: excited
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<unistd.h>
#include<errno.h>
#include<sys/time.h>
#include<time.h>
#include<pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX 100
#define PORT 8800
#define SA struct sockaddr

int g_socket=-1;
int g_flag=0;

void* thread_func(void* arg)
{
    char buffer[MAX];
    int bytes_received;
    struct timeval tv;

    while(TRUE)
    {
        memset(buffer,0,sizeof(buffer));
        bytes_received=recv(g_socket,buffer,MAX,0);
        if(bytes_received<=0)
        {
            printf("Connection closed by client\n");
            break;
        }
        else
        {
            gettimeofday(&tv,NULL);
            printf("Received message: %s \n",buffer);
            printf("Current time: %ld.%06ld\n",tv.tv_sec,tv.tv_usec);
        }
    }

    return NULL;
}

int main()
{
    int sockfd,newsockfd,clientlen;
    struct sockaddr_in servaddr,cliaddr;

    sockfd=socket(AF_INET,SOCK_STREAM,0);
    if(sockfd==-1)
    {
        printf("socket failed\n");
        exit(0);
    }

    bzero(&servaddr,sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_addr.s_addr=INADDR_ANY;
    servaddr.sin_port=htons(PORT);

    if(bind(sockfd,(SA*)&servaddr,sizeof(servaddr))<0)
    {
        printf("bind failed\n");
        exit(0);
    }

    listen(sockfd,5);
    clientlen=sizeof(cliaddr);

    while(TRUE)
    {
        newsockfd=accept(sockfd,(SA*)&cliaddr,&clientlen);
        if(newsockfd<0)
        {
            printf("accept failed\n");
            exit(0);
        }
        else
        {
            printf("Connection established with client %s :%d\n",inet_ntoa(cliaddr.sin_addr),ntohs(cliaddr.sin_port));
        }

        pthread_t thread_id;
        pthread_create(&thread_id,NULL,thread_func,(void*)newsockfd);
    }

    return 0;
}