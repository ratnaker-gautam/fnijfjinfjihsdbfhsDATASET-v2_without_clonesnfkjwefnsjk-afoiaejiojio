//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket for communication
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (const struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send data to the server
    char *data = "Hello from client";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from the server
    char buffer[256] = {0};
    if (recv(sockfd, buffer, 256, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the server
    printf("Data received from server: %s\n", buffer);

    // Close the socket connection
    close(sockfd);

    return 0;
}