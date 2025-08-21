//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: light-weight
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected from %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        recv(newsockfd, buffer, 1024, 0);
        printf("Received: %s\n", buffer);

        send(newsockfd, buffer, 1024, 0);
        printf("Sent: %s\n", buffer);

        close(newsockfd);
    }

    return 0;
}