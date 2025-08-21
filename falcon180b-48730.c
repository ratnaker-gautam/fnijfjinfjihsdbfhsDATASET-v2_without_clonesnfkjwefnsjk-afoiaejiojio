//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = atoi("8080");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", portno);

    listen(sockfd, 5);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection established with client at IP address %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, sizeof(buffer));

            n = read(newsockfd, buffer, sizeof(buffer));

            if (n < 0)
            {
                perror("read failed");
                exit(EXIT_FAILURE);
            }

            if (n == 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Message received from client: %s\n", buffer);

            if (send(newsockfd, buffer, sizeof(buffer), 0) < 0)
            {
                perror("send failed");
                exit(EXIT_FAILURE);
            }
        }

        close(newsockfd);
    }

    return 0;
}