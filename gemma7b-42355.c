//Gemma-7B DATASET v1.0 Category: Networking ; Style: Linus Torvalds
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT 8888

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Client connected: %s\n", inet_ntop(AF_INET, &client_addr.sin_addr, buffer, sizeof(buffer)));

        memset(buffer, 0, sizeof(buffer));
        read(newsockfd, buffer, 1024);

        printf("Received: %s\n", buffer);

        memset(buffer, 0, sizeof(buffer));
        sprintf(buffer, "Hello, %s!", buffer);

        write(newsockfd, buffer, strlen(buffer) + 1);

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}