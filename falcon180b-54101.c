//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 12345
#define SERVER_IP "127.0.0.1"
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        exit(1);
    }

    printf("Connected to server\n");

    // Receive message from server
    if (recv(sockfd, buffer, BUF_SIZE, 0) == -1) {
        perror("Receive failed");
        exit(1);
    }

    printf("Message from server: %s\n", buffer);

    // Send message to server
    if (send(sockfd, "Hello, server", strlen("Hello, server"), 0) == -1) {
        perror("Send failed");
        exit(1);
    }

    printf("Message sent to server\n");

    // Close socket
    close(sockfd);

    return 0;
}