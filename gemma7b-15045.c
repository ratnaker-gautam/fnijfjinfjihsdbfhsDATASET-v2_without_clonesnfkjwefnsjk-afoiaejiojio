//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Send and receive data
    while (1)
    {
        // Receive data from the client
        int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Print the data received from the client
        printf("Received: %s\n", buffer);

        // Send data back to the client
        int bytes_sent = send(newsockfd, buffer, bytes_received, 0);
        if (bytes_sent < 0)
        {
            perror("Error sending data");
            break;
        }

        // Check if the client has disconnected
        if (bytes_received == 0)
        {
            break;
        }
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}