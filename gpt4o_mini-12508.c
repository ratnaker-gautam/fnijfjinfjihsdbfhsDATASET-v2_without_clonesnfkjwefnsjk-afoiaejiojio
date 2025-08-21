//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 5

void signal_handler(int signum) {
    printf("\nServer shutting down...\n");
    exit(0);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = read(client_socket, buffer, BUFFER_SIZE);
        if (bytes_read <= 0) {
            break;
        }
        printf("Survivor message: %s\n", buffer);

        // Echo back to client
        send(client_socket, buffer, bytes_read, 0);
    }

    close(client_socket);
    printf("A lost soul has wandered off...\n");
}

int main() {
    signal(SIGINT, signal_handler);

    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char welcome_message[] = "Welcome to the Last Refuge, Survivor!";

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }

    printf("The Last Refuge is operational! Survivors can connect...\n");

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("A new survivor has arrived!\n");

        // Send welcome message
        send(client_socket, welcome_message, sizeof(welcome_message), 0);

        // Handle the client in a separate thread (or function)
        if (fork() == 0) {
            close(server_socket); // Child doesn't need the listener
            handle_client(client_socket);
            exit(0);
        }
        close(client_socket); // Parent can close the connected socket
    }

    close(server_socket);
    return 0;
}