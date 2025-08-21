//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(5000);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections
    int newsockfd;
    while ((newsockfd = accept(sockfd, NULL, NULL)) != -1) {
        // Handle the connection
        char buffer[256];
        memset(buffer, 0, sizeof(buffer));
        if (recv(newsockfd, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        // Echo the message back to the client
        if (send(newsockfd, buffer, strlen(buffer), 0) == -1) {
            perror("send");
            return EXIT_FAILURE;
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}