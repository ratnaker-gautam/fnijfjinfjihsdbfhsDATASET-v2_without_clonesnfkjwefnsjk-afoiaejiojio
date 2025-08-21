//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: medieval
/*
 * Medieval Client-Server Application Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5

// Struct for storing client information
typedef struct {
    int sockfd;
    struct sockaddr_in address;
    char name[32];
} Client;

// Function for handling client requests
void handle_client(Client *client) {
    char buffer[256];
    read(client->sockfd, buffer, sizeof(buffer));
    printf("Received request from client: %s\n", buffer);
    char response[256];
    snprintf(response, sizeof(response), "Hello, %s!", client->name);
    write(client->sockfd, response, sizeof(response));
    close(client->sockfd);
}

// Main function
int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Setup server address
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        Client client;
        socklen_t client_len = sizeof(client.address);
        client.sockfd = accept(sockfd, (struct sockaddr *)&client.address, &client_len);
        if (client.sockfd < 0) {
            perror("Error accepting connection");
            continue;
        }
        printf("Received connection from %s\n", inet_ntoa(client.address.sin_addr));
        handle_client(&client);
    }

    close(sockfd);
    return 0;
}