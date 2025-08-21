//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int client_sockets[MAX_CLIENTS];

void broadcast_message(const char *message, int sender_fd) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] != 0 && client_sockets[i] != sender_fd) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Client: %s\n", buffer);
        broadcast_message(buffer, client_fd);
    }
    close(client_fd);
}

void sigchld_handler(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int server_fd, new_client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    signal(SIGCHLD, sigchld_handler); // Handle child processes

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d.\n", PORT);

    while (1) {
        new_client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_client_fd < 0) {
            perror("accept failed");
            continue;
        }

        // Inform about the new connection
        printf("New client connected: %d\n", new_client_fd);

        // Add client socket to array
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = new_client_fd;
                break;
            }
        }

        // Create a new process for the client
        if (fork() == 0) {
            close(server_fd); // Close the server socket in the child process
            handle_client(new_client_fd);
            exit(0);
        }

        close(new_client_fd); // Close the new client socket in the parent process
    }

    // Cleanup
    close(server_fd);
    return 0;
}