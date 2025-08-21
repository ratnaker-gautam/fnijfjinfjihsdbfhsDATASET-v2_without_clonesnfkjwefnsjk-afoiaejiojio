//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define SERVER_PORT 8080
#define MAX_CLIENT_CONNECTIONS 5

int main(int argc, char *argv[]) {
    int sockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(SERVER_PORT);

    // Bind the server socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", SERVER_PORT);

    while (1) {
        // Accept an incoming connection
        client_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
        if (client_sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle the client connection
        while (1) {
            read(client_sockfd, buffer, 256);
            printf("Client message: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            send(client_sockfd, message, strlen(message), 0);

            // Check if the client wants to disconnect
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }
        }

        // Close the client socket
        close(client_sockfd);
    }

    return 0;
}