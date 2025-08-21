//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define HOSTNAME "localhost"
#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];
    time_t t;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buffer, "Hello, %s!", HOSTNAME);
    write(newsockfd, buffer, strlen(buffer));

    // Receive a message from the client
    read(newsockfd, buffer, 1024);
    printf("Client: %s\n", buffer);

    // Close the connection
    close(newsockfd);
    close(sockfd);

    t = time(NULL);
    printf("Time spent listening: %ld seconds\n", t);

    return 0;
}