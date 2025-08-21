//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the server's address and port
#define SERVER_ADDR "127.0.0.1"
#define SERVER_PORT 8080

// Define the maximum size of the message buffer
#define MAX_BUFFER_SIZE 1024

// Main function
int main() {
    // Create a socket for communication
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    // Configure the server's address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        perror("inet_pton() failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Create a message buffer
    char buffer[MAX_BUFFER_SIZE];

    // Send a message to the server
    strcpy(buffer, "Hello from the client!");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    memset(buffer, 0, MAX_BUFFER_SIZE);
    if (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) < 0) {
        perror("recv() failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Print the response from the server
    printf("Response from the server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}