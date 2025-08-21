//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <netdb.h>

#define MAX_CONN 10
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, numbytes, client_addr_len;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CONN);

    // Client connection loop
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);

        // Check if the client is connected
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Send a welcome message to the client
        char message[] = "Welcome to the C Network Topology Mapper!";
        send(newsockfd, message, strlen(message), 0);

        // Receive data from the client
        char buffer[BUFFER_SIZE];
        numbytes = recv(newsockfd, buffer, BUFFER_SIZE, 0);

        // Check if the client has sent data
        if (numbytes > 0)
        {
            // Print the data received from the client
            printf("Client: %s\n", buffer);
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}