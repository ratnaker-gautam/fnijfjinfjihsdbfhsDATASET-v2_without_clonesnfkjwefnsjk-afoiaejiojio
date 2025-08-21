//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MESSAGE_SIZE 1024

int main() {
    int server_fd, client_fds[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    int num_clients = 0;
    char message[MAX_MESSAGE_SIZE];

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket() failed");
        return 1;
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        return 1;
    }

    while (1) {
        // Accept incoming connections
        client_fds[num_clients] = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_fds[num_clients] < 0) {
            perror("accept() failed");
            continue;
        }

        // Send a welcome message to the new client
        strcpy(message, "Welcome to the chat server!\n");
        send(client_fds[num_clients], message, strlen(message), 0);

        // Increment the number of clients
        num_clients++;

        // Fork a new process to handle each client
        if (fork() == 0) {
            // Close the server socket in the child process
            close(server_fd);

            // Handle the client until it disconnects
            while (1) {
                // Receive a message from the client
                int message_size = recv(client_fds[num_clients], message, MAX_MESSAGE_SIZE, 0);
                if (message_size <= 0) {
                    break;
                }

                // Send the message to all other clients
                for (int i = 0; i < num_clients; i++) {
                    if (i != num_clients) {
                        send(client_fds[i], message, message_size, 0);
                    }
                }
            }

            // Close the client socket
            close(client_fds[num_clients]);

            // Exit the child process
            exit(0);
        }

        // Close the client socket in the parent process
        close(client_fds[num_clients]);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}