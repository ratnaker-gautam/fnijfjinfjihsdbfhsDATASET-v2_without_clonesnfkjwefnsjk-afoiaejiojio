//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, port = 8080;
    struct sockaddr_in addr;
    char buffer[1024];

    // Create a socket for listening.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error: Could not create socket.");
        return -1;
    }
    printf("Socket created.\n");

    // Initialize the address structure.
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    // Bind the socket to the address.
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Error: Could not bind socket.");
        close(sockfd);
        return -1;
    }
    printf("Socket bound.\n");

    // Listen for incoming connections.
    if (listen(sockfd, 5) < 0) {
        perror("Error: Could not listen on socket.");
        close(sockfd);
        return -1;
    }
    printf("Listening for incoming connections on port %d.\n", port);

    // Accept incoming connections.
    int client_sockfd;
    while ((client_sockfd = accept(sockfd, (struct sockaddr*)NULL, NULL)) > 0) {
        printf("Client connected.\n");

        // Read the HTTP request.
        memset(buffer, 0, sizeof(buffer));
        int n = read(client_sockfd, buffer, sizeof(buffer) - 1);
        if (n < 0) {
            perror("Error: Could not read request.");
            close(client_sockfd);
            continue;
        }
        printf("Request: %s\n", buffer);

        // Send a simple response.
        char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 12\r\n\r\nHello World!";
        n = write(client_sockfd, response, sizeof(response) - 1);
        if (n < 0) {
            perror("Error: Could not write response.");
            close(client_sockfd);
            continue;
        }
        printf("Response sent.\n");

        // Close the client socket.
        close(client_sockfd);
        printf("Client disconnected.\n");
    }

    // Close the listening socket.
    close(sockfd);
    printf("Listening socket closed.\n");

    return 0;
}