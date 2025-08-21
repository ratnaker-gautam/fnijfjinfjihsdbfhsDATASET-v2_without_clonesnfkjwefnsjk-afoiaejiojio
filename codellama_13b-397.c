//Code Llama-13B DATASET v1.0 Category: Networking ; Style: Sherlock Holmes
// A unique C Networking example program in a Sherlock Holmes style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    char buffer[256];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Could not create socket.\n");
        return 1;
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Could not connect to server.\n");
        return 1;
    }

    // Send a message to the server
    strcpy(buffer, "Hello, server!");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        printf("Error: Could not send message to server.\n");
        return 1;
    }

    // Receive a message from the server
    memset(buffer, 0, 256);
    if (recv(sockfd, buffer, 255, 0) < 0) {
        printf("Error: Could not receive message from server.\n");
        return 1;
    }

    // Print the received message
    printf("Received message from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}