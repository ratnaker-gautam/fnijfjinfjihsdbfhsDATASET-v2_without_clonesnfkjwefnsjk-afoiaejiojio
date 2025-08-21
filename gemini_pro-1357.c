//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define MAX_CLIENTS 10

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[256];
    int i, n;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind server socket to address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    client_addr_len = sizeof(client_addr);
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            return EXIT_FAILURE;
        }

        // Send welcome message to client
        n = sprintf(buffer, "Welcome to the multiplayer shell!\n");
        send(client_socket, buffer, n, 0);

        // Fork a new process to handle the client
        if (fork() == 0) {
            close(server_socket);

            // Receive commands from client
            while (1) {
                n = recv(client_socket, buffer, sizeof(buffer), 0);
                if (n <= 0) {
                    break;
                }

                // Execute command on server
                FILE *fp = popen(buffer, "r");
                if (fp == NULL) {
                    n = sprintf(buffer, "Error executing command.\n");
                    send(client_socket, buffer, n, 0);
                } else {
                    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
                        n = send(client_socket, buffer, strlen(buffer), 0);
                        if (n <= 0) {
                            break;
                        }
                    }
                    pclose(fp);
                }
            }

            close(client_socket);
            exit(0);
        } else {
            close(client_socket);
        }
    }

    // Close server socket
    close(server_socket);
    return EXIT_SUCCESS;
}