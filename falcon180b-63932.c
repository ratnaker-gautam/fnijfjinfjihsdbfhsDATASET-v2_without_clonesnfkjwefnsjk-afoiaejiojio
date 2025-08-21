//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n, len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        return 1;
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error binding socket\n");
        return 1;
    }

    listen(sockfd, 5);

    while (1)
    {
        printf("Waiting for connection...\n");
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd < 0)
        {
            printf("Error accepting connection\n");
            continue;
        }
        printf("Connection accepted\n");

        while (1)
        {
            bzero(buffer, BUFFER_SIZE);
            n = read(newsockfd, buffer, BUFFER_SIZE);
            if (n < 0)
            {
                printf("Error reading from socket\n");
                break;
            }
            else if (n == 0)
            {
                printf("Client disconnected\n");
                break;
            }
            else
            {
                printf("Received message: %s\n", buffer);
                send(newsockfd, buffer, strlen(buffer), 0);
            }
        }
        close(newsockfd);
    }

    close(sockfd);

    return 0;
}