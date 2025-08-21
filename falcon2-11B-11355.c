//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_SIZE 100
#define BUFFER_SIZE 1024
#define PORT 50000

int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set up the socket address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a ping request
    char request[MAX_SIZE] = "Ping request";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send error");
        exit(EXIT_FAILURE);
    }

    // Receive a response
    char response[MAX_SIZE];
    if (recv(sockfd, response, MAX_SIZE, 0) < 0) {
        perror("receive error");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    printf("Response: %s\n", response);

    return 0;
}