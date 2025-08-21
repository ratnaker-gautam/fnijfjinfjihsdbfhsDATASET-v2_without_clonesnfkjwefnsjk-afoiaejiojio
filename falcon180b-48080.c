//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<netinet/in.h>
#include<sys/time.h>
#include<time.h>
#include<pthread.h>
#include<semaphore.h>

#define MAX 100
#define PORT "8888"
#define SERVER "127.0.0.1"
#define SA struct sockaddr
#define MAX_CLIENTS 10
#define TRUE 1
#define FALSE 0
#define BUFFER_SIZE 1024

int main(int argc, char **argv)
{
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    pthread_t thread_id;
    sem_t mutex;

    sem_init(&mutex, 0, 1);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("socket creation failed");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(atoi(PORT));

    if (connect(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("connection failed");
        exit(0);
    }

    printf("connected to server\n");

    while (1)
    {
        bzero(buffer, BUFFER_SIZE);
        valread = read(sockfd, buffer, BUFFER_SIZE);

        if (valread <= 0)
        {
            printf("disconnected from server\n");
            exit(0);
        }

        buffer[valread] = '\0';
        printf("%s", buffer);
    }

    close(sockfd);

    return 0;
}