//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: creative
// C Chat Server Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024

int main() {
    int sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUF_SIZE];
    char msg[BUF_SIZE];
    int i;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed!");
        exit(1);
    }

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9999);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed!");
        exit(1);
    }

    // Listen for clients
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("Listen failed!");
        exit(1);
    }

    printf("Server started on port 9999\n");

    // Accept client connections
    while (1) {
        client_len = sizeof(client_addr);
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("Client connection failed!");
            exit(1);
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive messages from client
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            if (read(client_sockfd, buffer, BUF_SIZE) < 0) {
                perror("Read failed!");
                break;
            }
            printf("Client message: %s\n", buffer);

            // Send message to all clients
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (i != client_sockfd) {
                    send(i, buffer, strlen(buffer), 0);
                }
            }
        }

        // Close client connection
        close(client_sockfd);
        printf("Client disconnected\n");
    }

    // Close server socket
    close(sockfd);

    return 0;
}