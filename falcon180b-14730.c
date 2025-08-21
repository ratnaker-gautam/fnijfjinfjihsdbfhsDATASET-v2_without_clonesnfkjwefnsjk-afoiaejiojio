//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error opening socket");
        exit(1);
    }

    bzero(serv_addr.sin_zero, 8);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);
    printf("Server listening on port 8080\n");

    while (1)
    {
        int addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (newsockfd < 0)
        {
            printf("Error accepting connection");
            exit(1);
        }

        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, 1024);
            n = recv(newsockfd, buffer, 1024, 0);
            if (n < 0)
            {
                printf("Error receiving data");
                exit(1);
            }

            if (n == 0)
            {
                printf("Connection closed by client\n");
                break;
            }

            printf("Received data: %s", buffer);

            if (send(newsockfd, buffer, n, 0) < 0)
            {
                printf("Error sending data");
                exit(1);
            }
        }

        close(newsockfd);
    }

    return 0;
}