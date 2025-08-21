//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;
    char *message = "Welcome to the server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Failed to create socket\n");
        exit(0);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Failed to bind socket\n");
        exit(0);
    }

    listen(sockfd, 5);

    printf("Server listening on port %d\n", portno);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (newsockfd < 0)
        {
            printf("Failed to accept connection\n");
            exit(0);
        }

        printf("Connection accepted from client\n");

        send(newsockfd, message, strlen(message), 0);

        while (1)
        {
            bzero(buffer, MAX);
            n = recv(newsockfd, buffer, MAX, 0);

            if (n < 0)
            {
                printf("Failed to receive data\n");
                exit(0);
            }

            printf("Data received from client: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0)
            {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }
        }
    }

    close(sockfd);

    return 0;
}