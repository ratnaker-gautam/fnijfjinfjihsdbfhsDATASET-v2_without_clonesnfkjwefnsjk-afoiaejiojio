//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: automated
/*
 * Simple Chat Server
 *
 * Author: Akash Raghunathan
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, bytes_read, bytes_sent;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind and listen
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }
    listen(sockfd, 3);

    // Accept connection
    new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_sockfd < 0) {
        perror("accept() failed");
        exit(1);
    }

    // Receive and send messages
    while (1) {
        bytes_read = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_read <= 0) {
            break;
        }
        printf("Received message: %s\n", buffer);

        bytes_sent = send(new_sockfd, buffer, bytes_read, 0);
        if (bytes_sent < 0) {
            perror("send() failed");
            break;
        }
    }

    // Close socket
    close(new_sockfd);
    close(sockfd);

    return 0;
}