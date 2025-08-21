//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, port, err, client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(SERVER_PORT));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket to the server port
    err = bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (err == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    client_len = sizeof(client_addr);
    while (1)
    {
        // Receive a message from a client
        char buffer[BUFFER_SIZE];
        err = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &client_len);
        if (err == -1)
        {
            perror("Error receiving message");
            exit(1);
        }

        // Print the message to the console
        printf("Received message: %s", buffer);

        // Send a response to the client
        char response[BUFFER_SIZE];
        sprintf(response, "Hello, %s!", client_addr.sin_addr.s_addr);
        err = sendto(sockfd, response, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, client_len);
        if (err == -1)
        {
            perror("Error sending response");
            exit(1);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}