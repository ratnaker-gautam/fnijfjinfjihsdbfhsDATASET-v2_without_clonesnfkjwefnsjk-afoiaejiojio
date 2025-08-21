//Gemma-7B DATASET v1.0 Category: Chat server ; Style: retro
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 5

int main() {
    int sockfd, clientfd[MAX_CLIENTS], num_clients = 0;
    char buffer[1024], client_name[256];
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd == -1) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(65535);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        return 1;
    }

    printf("Server is listening on port 65535...\n");

    while (1) {
        clientfd[num_clients] = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd[num_clients] == -1) {
            perror("Error accepting client");
            continue;
        }

        num_clients++;

        printf("Client %d connected: %s\n", num_clients, client_addr.sin_addr.s_addr);

        // Get client name
        recv(clientfd[num_clients], client_name, 256, NULL);
        printf("Client name: %s\n", client_name);

        // Send welcome message
        send(clientfd[num_clients], "Welcome to the chat room!", 24, NULL);

        // Listen for client messages
        while (1) {
            // Receive message from client
            recv(clientfd[num_clients], buffer, 1024, NULL);

            // Print message to server
            printf("Client %d: %s\n", num_clients, buffer);

            // Send message to all clients
            for (int i = 0; i < num_clients; i++) {
                if (clientfd[i] != clientfd[num_clients]) {
                    send(clientfd[i], buffer, strlen(buffer) + 1, NULL);
                }
            }

            // Check if client has disconnected
            if (strcmp(buffer, "disconnect") == 0) {
                break;
            }
        }

        // Close client connection
        close(clientfd[num_clients]);
        num_clients--;
    }

    return 0;
}