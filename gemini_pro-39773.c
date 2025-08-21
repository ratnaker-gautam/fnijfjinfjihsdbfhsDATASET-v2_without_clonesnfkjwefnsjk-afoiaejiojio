//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;  // IPv4
    server_addr.sin_port = htons(PORT);  // Port number
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // IP address

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    // Send a message to the server
    char *message = "Hello, world!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive a message from the server
    char buffer[BUFFER_SIZE];
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the message from the server
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sockfd);
    return 0;
}