//Gemma-7B DATASET v1.0 Category: Firewall ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, clientlen, i, j, k, l, m;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024], msg[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(sockfd, 5);

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);

        printf("Received: %s\n", buffer);

        sprintf(msg, "Hello, %s!", buffer);
        write(newsockfd, msg, strlen(msg) + 1);

        close(newsockfd);
    }

    return 0;
}