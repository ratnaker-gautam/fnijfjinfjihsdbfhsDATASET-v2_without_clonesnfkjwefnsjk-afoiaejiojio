//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_SIZE 1024

int main()
{
    int sockfd, new_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);
    int n;
    char buffer[MAX_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address and port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, addrlen) < 0)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1)
    {
        // Accept the connection
        new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (new_sockfd < 0)
        {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        memset(buffer, 0, MAX_SIZE);
        n = read(new_sockfd, buffer, MAX_SIZE);
        if (n < 0)
        {
            perror("Read failed");
            exit(EXIT_FAILURE);
        }

        // Process the data
        printf("Received data: %s", buffer);

        // Write data to the client
        memset(buffer, 0, MAX_SIZE);
        strcpy(buffer, "Hello from the server!");
        n = write(new_sockfd, buffer, strlen(buffer));
        if (n < 0)
        {
            perror("Write failed");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(new_sockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}