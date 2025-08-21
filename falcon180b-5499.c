//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>

#define TRUE 1
#define FALSE 0
#define PORT 80
#define MAX 100

struct hostent* gethostbyname(char*);
void ping(char*,int);

int main(int argc, char* argv[])
{
    if(argc<2)
    {
        printf("Usage:./program hostname\n");
        exit(1);
    }

    char* hostname=argv[1];

    ping(hostname,PORT);

    return 0;
}

void ping(char* hostname,int port)
{
    int sockfd,n;
    struct sockaddr_in serv_addr;
    char send_data[MAX];
    char recv_data[MAX];

    printf("Connecting to %s on port %d\n",hostname,port);

    if((sockfd=socket(AF_INET,SOCK_STREAM,0))<0)
    {
        printf("Socket creation failed\n");
        exit(1);
    }

    serv_addr.sin_family=AF_INET;
    serv_addr.sin_port=htons(port);

    if(inet_pton(AF_INET,hostname,&serv_addr.sin_addr)<=0)
    {
        printf("Invalid address/hostname\n");
        exit(1);
    }

    if(connect(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0)
    {
        printf("Connection failed\n");
        exit(1);
    }

    printf("Connected to %s\n",inet_ntoa(serv_addr.sin_addr));

    while(TRUE)
    {
        memset(send_data,'A',sizeof(send_data));
        send(sockfd,send_data,sizeof(send_data),0);
        memset(recv_data,0,sizeof(recv_data));
        n=recv(sockfd,recv_data,sizeof(recv_data),0);
        if(n<=0)
        {
            printf("Disconnected\n");
            break;
        }
        printf("Received: %s\n",recv_data);
    }

    close(sockfd);
}

struct hostent* gethostbyname(char* name)
{
    struct hostent* host;
    int err;

    if((host=gethostbyname(name))==NULL)
    {
        if(errno!=0)
            printf("Host not found: %s\n",strerror(errno));
        else
            printf("Host not found\n");
        exit(1);
    }

    return host;
}