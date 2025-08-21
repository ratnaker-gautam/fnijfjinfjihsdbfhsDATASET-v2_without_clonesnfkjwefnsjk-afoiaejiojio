//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_START 1
#define PORT_END 65535

int main()
{
    int sockfd, newsockfd, port, i, host_len;
    struct sockaddr_in sock_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(PORT_START);
    sock_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr));

    for (i = PORT_START; i <= PORT_END; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &host_len);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        recv(newsockfd, buffer, 1024, 0);
        printf("Received: %s\n", buffer);

        send(newsockfd, "Hello, client!", 13, 0);
        close(newsockfd);
    }

    close(sockfd);

    return 0;
}