//Gemma-7B DATASET v1.0 Category: Networking ; Style: active
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, clilen;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    listen(sockfd, &clilen);
    newsockfd = accept(sockfd, NULL, NULL);

    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    printf("Client connected: %d\n", newsockfd);

    while (1)
    {
        int nread = read(newsockfd, buffer, 1024);

        if (nread < 0)
        {
            perror("Error reading from socket");
            break;
        }

        printf("Received: %s\n", buffer);

        int nwrite = write(newsockfd, buffer, nread);

        if (nwrite < 0)
        {
            perror("Error writing to socket");
            break;
        }

        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}