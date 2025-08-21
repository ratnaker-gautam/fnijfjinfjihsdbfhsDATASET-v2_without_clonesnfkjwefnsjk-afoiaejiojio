//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>

// A simple chat server program
int main() {

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    while ((client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {

        // Print the client's IP address and port
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send a welcome message to the client
        const char *welcome_msg = "Welcome to the chat server!\n";
        if (send(client_sockfd, welcome_msg, strlen(welcome_msg), 0) == -1) {
            perror("send");
            close(client_sockfd);
            continue;
        }

        // Receive messages from the client
        char buffer[1024];
        while (recv(client_sockfd, buffer, sizeof(buffer), 0) > 0) {

            // Print the message received from the client
            printf("Client: %s", buffer);

            // Send the message back to the client
            if (send(client_sockfd, buffer, strlen(buffer), 0) == -1) {
                perror("send");
                close(client_sockfd);
                break;
            }
        }

        // Close the client socket
        close(client_sockfd);
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}