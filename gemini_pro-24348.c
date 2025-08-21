//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444
#define MAX_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_SIZE];
    int len;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Send data to the server
    strcpy(buffer, "Hello from client!");
    len = strlen(buffer);
    if (send(sockfd, buffer, len, 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from the server
    memset(buffer, 0, MAX_SIZE);
    len = recv(sockfd, buffer, MAX_SIZE, 0);
    if (len < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the server
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}