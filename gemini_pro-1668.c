//GEMINI-pro DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen() failed");
        return EXIT_FAILURE;
    }

    // Accept a connection
    int connfd = accept(sockfd, NULL, NULL);
    if (connfd < 0) {
        perror("accept() failed");
        return EXIT_FAILURE;
    }

    // Send a message to the client
    char *message = "Hello, my love!\n";
    int len = strlen(message);
    if (send(connfd, message, len, 0) < 0) {
        perror("send() failed");
        return EXIT_FAILURE;
    }

    // Receive a message from the client
    char buffer[1024];
    int n = recv(connfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv() failed");
        return EXIT_FAILURE;
    }

    // Print the message from the client
    printf("Your words are like a sweet melody to my soul: %s\n", buffer);

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}