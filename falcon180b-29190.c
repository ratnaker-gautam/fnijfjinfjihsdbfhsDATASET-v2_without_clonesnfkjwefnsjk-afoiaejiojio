//Falcon-180B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX 1024
#define PORT "8888"
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    char *message;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Socket creation failed");
        exit(1);
    }

    portno = atoi(PORT);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

    if (newsockfd < 0)
    {
        printf("Connection failed");
        exit(1);
    }

    message = "Hello, I am ready to receive your message.\n";
    send(newsockfd, message, strlen(message), 0);

    while(1)
    {
        bzero(buffer, MAX);
        recv(newsockfd, buffer, MAX, 0);
        puts(buffer);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}