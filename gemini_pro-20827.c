//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT "9000"
#define BACKLOG 10

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(atoi(PORT));
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd;
    while ((client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {
        // Fork a child process to handle the connection
        if (fork() == 0) {
            // Close the listening socket
            close(sockfd);

            // Send a welcome message to the client
            char welcome[] = "Welcome to the chat server!\n";
            if (send(client_sockfd, welcome, strlen(welcome), 0) == -1) {
                perror("send");
                exit(EXIT_FAILURE);
            }

            // Receive messages from the client
            char buffer[256];
            while (recv(client_sockfd, buffer, sizeof(buffer), 0) > 0) {
                // Echo the message back to the client
                if (send(client_sockfd, buffer, strlen(buffer), 0) == -1) {
                    perror("send");
                    exit(EXIT_FAILURE);
                }
            }

            // Close the client socket
            close(client_sockfd);

            // Exit the child process
            exit(EXIT_SUCCESS);
        }
    }

    // Close the listening socket
    close(sockfd);

    return EXIT_SUCCESS;
}