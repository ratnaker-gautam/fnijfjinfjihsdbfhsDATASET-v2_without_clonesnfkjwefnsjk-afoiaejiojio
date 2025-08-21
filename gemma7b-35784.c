//Gemma-7B DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    listen(sockfd, &clientlen);

    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    printf("Client connected: %d\n", newsockfd);

    while (1)
    {
        memset(buffer, 0, 1024);
        int bytesRead = read(newsockfd, buffer, 1024);
        if (bytesRead > 0)
        {
            printf("Received: %s\n", buffer);
            write(newsockfd, buffer, bytesRead);
        }
        else if (bytesRead == 0)
        {
            printf("Client disconnected: %d\n", newsockfd);
            break;
        }
        else
        {
            perror("Error reading/writing");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}