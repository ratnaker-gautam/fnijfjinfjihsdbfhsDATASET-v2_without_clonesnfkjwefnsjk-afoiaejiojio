//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to a port.
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections.
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    while ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen)) != -1) {
        // Fork a child process to handle the new connection.
        int pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        } else if (pid == 0) {
            // Child process.
            close(sockfd);

            // Read messages from the client.
            char buffer[256];
            while (recv(newsockfd, buffer, sizeof(buffer), 0) > 0) {
                // Echo the messages back to the client.
                send(newsockfd, buffer, strlen(buffer), 0);
            }

            // Close the connection.
            close(newsockfd);

            // Exit the child process.
            exit(EXIT_SUCCESS);
        } else {
            // Parent process.
            close(newsockfd);
        }
    }

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}