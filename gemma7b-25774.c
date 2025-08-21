//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: retro
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    printf("Server listening on port %d...\n", SERVER_PORT);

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

        char message[1024];
        read(newsockfd, message, 1024);
        printf("Received: %s\n", message);

        write(newsockfd, message, strlen(message) + 1);
        close(newsockfd);
    }

    return 0;
}