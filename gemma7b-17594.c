//Gemma-7B DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <string.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a welcome message to the client
    snprintf(buffer, BUFFER_SIZE, "Hello, %s! Welcome to the server!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer));

    // Receive a message from the client
    read(newsockfd, buffer, BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Send a response to the client
    snprintf(buffer, BUFFER_SIZE, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer));

    // Close the client connection
    close(newsockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}