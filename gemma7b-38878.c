//Gemma-7B DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <stdlib.h>

#define SERVER_PORT 8888

int main()
{
    int sockfd, newsockfd, port;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // Send a welcome message to the client
    send(newsockfd, "Welcome to the chat server!", 29, 0);

    // Enter the chat loop
    while (1)
    {
        // Receive a message from the client
        recv(newsockfd, buffer, 1024, 0);

        // Print the message to the server console
        printf("Client: %s\n", buffer);

        // Send a message back to the client
        send(newsockfd, buffer, strlen(buffer) + 1, 0);

        // Check if the client has disconnected
        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}