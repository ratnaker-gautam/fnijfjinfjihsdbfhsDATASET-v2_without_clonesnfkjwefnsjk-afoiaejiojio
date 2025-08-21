//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define MAX_MSG_LEN 1024

// Structure to hold client information
typedef struct client {
    int sockfd;
    char username[32];
} client;

// Array of clients
client clients[MAX_CLIENTS];

// Main function
int main() {
    // Create a socket
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    int bind_result = bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bind_result == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    int listen_result = listen(server_sockfd, MAX_CLIENTS);
    if (listen_result == -1) {
        perror("listen");
        exit(1);
    }

    // Main server loop
    while (1) {
        // Accept incoming connections
        int client_sockfd = accept(server_sockfd, NULL, NULL);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Get the client's username
        char username[32];
        int username_len = recv(client_sockfd, username, sizeof(username), 0);
        if (username_len == -1) {
            perror("recv");
            close(client_sockfd);
            continue;
        }

        // Add the client to the array of clients
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == 0) {
                clients[i].sockfd = client_sockfd;
                strcpy(clients[i].username, username);
                break;
            }
        }

        // Send a welcome message to the client
        char welcome_msg[MAX_MSG_LEN];
        sprintf(welcome_msg, "Welcome to the chat server, %s!", username);
        int welcome_msg_len = send(client_sockfd, welcome_msg, strlen(welcome_msg), 0);
        if (welcome_msg_len == -1) {
            perror("send");
            close(client_sockfd);
            continue;
        }

        // Main client loop
        while (1) {
            // Receive a message from the client
            char msg[MAX_MSG_LEN];
            int msg_len = recv(client_sockfd, msg, sizeof(msg), 0);
            if (msg_len == -1) {
                perror("recv");
                close(client_sockfd);
                break;
            } else if (msg_len == 0) {
                // Client has disconnected
                printf("%s has disconnected.\n", username);
                close(client_sockfd);
                break;
            }

            // Send the message to all other clients
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd != client_sockfd && clients[i].sockfd != 0) {
                    int send_result = send(clients[i].sockfd, msg, msg_len, 0);
                    if (send_result == -1) {
                        perror("send");
                        close(clients[i].sockfd);
                        continue;
                    }
                }
            }
        }
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}