//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5

int main()
{
    int sockfd, newsockfd, portno, clilen, numclients;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        printf("Error in creating socket\n");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error in binding socket\n");
        exit(1);
    }

    if (listen(sockfd, MAX_CLIENTS) < 0)
    {
        printf("Error in listening\n");
        exit(1);
    }

    while (1)
    {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (newsockfd < 0)
        {
            printf("Error in accepting connection\n");
            exit(1);
        }

        numclients = 0;
        while (numclients < MAX_CLIENTS)
        {
            numclients++;
            printf("Client %d connected\n", numclients);
            sleep(2);
        }

        printf("Client %d disconnected\n", numclients);
        close(newsockfd);
    }

    return 0;
}