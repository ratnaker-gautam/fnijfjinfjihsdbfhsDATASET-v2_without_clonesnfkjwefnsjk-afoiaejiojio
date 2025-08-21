//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Port number
#define PORT 8080

// Maximum buffer size
#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    char *message = "Hello world!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);
    if (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Print the message from the server
    printf("Received message from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}