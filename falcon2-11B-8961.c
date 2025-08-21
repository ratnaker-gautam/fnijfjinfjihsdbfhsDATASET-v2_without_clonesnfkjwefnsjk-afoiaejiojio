//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: rigorous
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, connfd, n;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Error opening socket");
        return 1;
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error on binding");
        return 1;
    }

    listen(sockfd, 5);

    while (1)
    {
        connfd = accept(sockfd, (struct sockaddr*)&cli_addr, &n);
        if (connfd < 0)
        {
            perror("Error on accept");
            return 1;
        }

        printf("Connected to: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buffer[1024];
        bzero(buffer, sizeof(buffer));

        while ((n = recv(connfd, buffer, sizeof(buffer), 0)) > 0)
        {
            printf("Received: %s\n", buffer);
        }

        printf("Connection closed\n");
        close(connfd);
    }

    return 0;
}