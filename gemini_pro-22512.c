//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

// Watson's message to Holmes
#define WATSON_MSG "Watson: Sir, the server is listening on port %d."

// Holmes's response to Watson
#define HOLMES_MSG "Holmes: Excellent, Watson! I shall listen attentively."

int main() {
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the server's IP address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (clientfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read the message from Watson
    char buffer[1024];
    int n = read(clientfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Print Watson's message
    printf("%s\n", buffer);

    // Send a response to Watson
    n = write(clientfd, HOLMES_MSG, strlen(HOLMES_MSG));
    if (n < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(clientfd);

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}