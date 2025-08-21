//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void chat_with_clients(int client_socket, int *client_sockets, int max_clients);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed... Oh no!");
        exit(EXIT_FAILURE);
    }
    printf("✨ Socket created successfully! ✨\n");

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed! ⚠️");
        exit(EXIT_FAILURE);
    }
    printf("🔒 Bind successful! Listening for incoming connections...\n");

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen error... Not good! 🚨");
        exit(EXIT_FAILURE);
    }
    
    int client_sockets[MAX_CLIENTS] = {0};

    while (1) {
        // Accept a new client
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed! Can't accept this one... 😱");
            continue;
        }
        printf("👥 New client connected! Socket FD: %d\n", client_socket);

        // Fork a new process for the client
        if (fork() == 0) {
            close(server_socket); // Child does not need the server socket
            handle_client(client_socket);
            exit(0);
        } else {
            close(client_socket); // Parent does not need the client socket
        }
    }

    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("📩 Message received: %s\n", buffer);

        // Echo the message back to the client
        write(client_socket, buffer, bytes_read);
    }

    if (bytes_read == 0) {
        printf("📭 Client disconnected.\n");
    } else {
        perror("Read failed");
    }
    
    close(client_socket);
    printf("🛑 Client socket closed.\n");
}