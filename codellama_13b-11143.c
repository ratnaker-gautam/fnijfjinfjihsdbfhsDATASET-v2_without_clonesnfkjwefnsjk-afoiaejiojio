//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: cheerful
/*
 * Cheerful C Socket Programming Example
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 *
 * This program creates a TCP socket and sends a message to a server.
 * The server responds with a message and the program prints the response.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    char buffer[256];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket()");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect()");
        exit(1);
    }

    // Send a message to the server
    char *message = "Hello, server!";
    n = send(sockfd, message, strlen(message), 0);
    if (n < 0) {
        perror("send()");
        exit(1);
    }

    // Receive a message from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv()");
        exit(1);
    }

    // Print the response from the server
    printf("Response from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}