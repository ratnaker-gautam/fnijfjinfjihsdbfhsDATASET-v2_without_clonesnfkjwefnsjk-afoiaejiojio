//Gemma-7B DATASET v1.0 Category: Firewall ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientlen;
    char buffer[BUFFER_SIZE];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, &clientlen);

    // Accept connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Read data from client
    read(newsockfd, buffer, BUFFER_SIZE);

    // Check if data is valid
    if (strcmp(buffer, "HELLO") != 0)
    {
        printf("Error: Invalid data received.\n");
        close(newsockfd);
        exit(1);
    }

    // Send data back to client
    write(newsockfd, "HELLO, WORLD!", BUFFER_SIZE);

    // Close connection
    close(newsockfd);

    return 0;
}