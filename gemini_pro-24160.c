//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    int bind_result = bind(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (bind_result == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept incoming connections.
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int clientfd;
    while ((clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len)) != -1) {
        // Process the request.
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(clientfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            perror("Error receiving request");
            close(clientfd);
            continue;
        }

        // Send the response.
        char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, world!";
        int bytes_sent = send(clientfd, response, strlen(response), 0);
        if (bytes_sent == -1) {
            perror("Error sending response");
            close(clientfd);
            continue;
        }

        // Close the connection.
        close(clientfd);
    }

    // Close the socket.
    close(sockfd);

    return 0;
}