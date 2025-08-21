//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, port, n, i, client_addr_len;
    struct sockaddr_in client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    port = 8888;
    if (bind(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    n = listen(sockfd, 5);
    if (n < 0)
    {
        perror("Error listening for clients");
        exit(1);
    }

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    char message[] = "Hello, world!";
    write(newsockfd, message, sizeof(message));

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}