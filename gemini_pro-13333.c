//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>

#define MAX_CLIENTS 100
#define MAX_NAME_LEN 256
#define MAX_MSG_LEN 1024

int server_socket;
int clients[MAX_CLIENTS];
int num_clients = 0;
char name_table[MAX_CLIENTS][MAX_NAME_LEN];
char msg_buffer[MAX_MSG_LEN];

void sigint_handler(int signum) {
    printf("\nShutting down server...\n");
    for (int i = 0; i < num_clients; i++) {
        close(clients[i]);
    }
    close(server_socket);
    exit(0);
}

int main() {
    signal(SIGINT, sigint_handler);

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket()");
        exit(1);
    }

    // Set server socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt()");
        exit(1);
    }

    // Bind server socket to address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1337);
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind()");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen()");
        exit(1);
    }

    printf("Server started on port 1337\n");

    // Main server loop
    while (1) {
        // Accept incoming connections
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept()");
            continue;
        }

        // Add client to clients array
        if (num_clients < MAX_CLIENTS) {
            clients[num_clients++] = client_socket;
        } else {
            close(client_socket);
        }

        // Get client name
        char name[MAX_NAME_LEN];
        memset(name, 0, sizeof(name));
        if (recv(client_socket, name, sizeof(name), 0) < 0) {
            perror("recv()");
            close(client_socket);
            continue;
        }

        // Add client name to name table
        strcpy(name_table[num_clients - 1], name);

        // Send welcome message to client
        sprintf(msg_buffer, "Welcome to the chat server, %s!\n", name);
        if (send(client_socket, msg_buffer, strlen(msg_buffer) + 1, 0) < 0) {
            perror("send()");
            close(client_socket);
            continue;
        }

        // Send client list to all clients
        memset(msg_buffer, 0, sizeof(msg_buffer));
        strcpy(msg_buffer, "Client list:");
        for (int i = 0; i < num_clients; i++) {
            strcat(msg_buffer, " ");
            strcat(msg_buffer, name_table[i]);
        }
        strcat(msg_buffer, "\n");
        for (int i = 0; i < num_clients; i++) {
            if (send(clients[i], msg_buffer, strlen(msg_buffer) + 1, 0) < 0) {
                perror("send()");
                close(clients[i]);
            }
        }

        // Process client messages
        while (1) {
            memset(msg_buffer, 0, sizeof(msg_buffer));
            if (recv(client_socket, msg_buffer, sizeof(msg_buffer), 0) < 0) {
                perror("recv()");
                close(client_socket);
                break;
            }

            // If client sent a message, broadcast message to all clients
            if (strlen(msg_buffer) > 0) {
                sprintf(msg_buffer, "%s: %s", name, msg_buffer);
                for (int i = 0; i < num_clients; i++) {
                    if (send(clients[i], msg_buffer, strlen(msg_buffer) + 1, 0) < 0) {
                        perror("send()");
                        close(clients[i]);
                    }
                }
            }

            // If client sent a quit message, remove client from chat server
            if (strcmp(msg_buffer, "/quit\n") == 0) {
                printf("%s has left the chat server\n", name);
                close(client_socket);

                // Remove client from clients array
                for (int i = 0; i < num_clients; i++) {
                    if (clients[i] == client_socket) {
                        for (int j = i; j < num_clients - 1; j++) {
                            clients[j] = clients[j + 1];
                        }
                        num_clients--;
                        break;
                    }
                }

                // Send client list to all clients
                memset(msg_buffer, 0, sizeof(msg_buffer));
                strcpy(msg_buffer, "Client list:");
                for (int i = 0; i < num_clients; i++) {
                    strcat(msg_buffer, " ");
                    strcat(msg_buffer, name_table[i]);
                }
                strcat(msg_buffer, "\n");
                for (int i = 0; i < num_clients; i++) {
                    if (send(clients[i], msg_buffer, strlen(msg_buffer) + 1, 0) < 0) {
                        perror("send()");
                        close(clients[i]);
                    }
                }

                break;
            }
        }
    }

    return 0;
}