//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, bytes_recv, n;
    struct sockaddr_in server;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket");
        return 1;
    }

    // Fill in the server address and port
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        printf("Error connecting to server");
        return 1;
    }

    // Send data to the server
    char buffer[] = "Hello, server!";
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        printf("Error sending data to server");
        return 1;
    }

    // Receive data from the server
    bytes_recv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_recv < 0) {
        printf("Error receiving data from server");
        return 1;
    }

    // Close the connection
    close(sockfd);

    return 0;
}