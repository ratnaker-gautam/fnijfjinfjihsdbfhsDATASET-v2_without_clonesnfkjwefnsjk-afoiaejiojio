//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: unmistakable
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define LISTEN_PORT 8888

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    serv_addr.sin_port = LISTEN_PORT;
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the server!", 20);

    // Receive data from the client
    read(newsockfd, buffer, 1024);

    // Print the data received from the client
    printf("Received data: %s", buffer);

    // Close the client connection
    close(newsockfd);

    return 0;
}