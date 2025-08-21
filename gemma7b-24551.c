//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: energetic
#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>

int main()
{
    int sockfd, newsockfd, clilen, n, port = 8080;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Listening for connections
    listen(sockfd, &clilen);
    printf("Server listening on port %d\n", port);

    // Accepting connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Data exchange
    n = read(newsockfd, buffer, 1024);
    if (n < 0)
    {
        perror("Error reading data");
        return 1;
    }

    printf("Received: %s\n", buffer);

    n = write(newsockfd, buffer, n);
    if (n < 0)
    {
        perror("Error writing data");
        return 1;
    }

    printf("Sent: %s\n", buffer);

    // Closing connections
    close(newsockfd);
    close(sockfd);

    return 0;
}