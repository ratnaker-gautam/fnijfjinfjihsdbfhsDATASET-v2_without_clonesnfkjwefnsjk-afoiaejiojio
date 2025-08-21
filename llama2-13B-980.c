//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client {
    int sock;
    char name[50];
};

// Function to create a new client socket
int create_client_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    return sock;
}

// Function to handle client connections
void handle_client(int sock) {
    char buffer[512];
    int bytes_read;

    while (1) {
        printf("Client connected...\n");

        // Read client message
        bytes_read = read(sock, buffer, 512);
        if (bytes_read < 0) {
            perror("read failed");
            exit(1);
        }

        printf("Received message: %s\n", buffer);

        // Send response back to client
        char* message = "Hello, client!";
        send(sock, message, strlen(message), 0);
    }
}

// Function to handle server requests
void handle_server(int sock) {
    char buffer[512];
    int bytes_read;

    while (1) {
        // Read request from client
        bytes_read = read(sock, buffer, 512);
        if (bytes_read < 0) {
            perror("read failed");
            exit(1);
        }

        printf("Received request: %s\n", buffer);

        // Send response back to client
        char* message = "Hello, server!";
        send(sock, message, strlen(message), 0);
    }
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
    };

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Create client socket and handle client connections
    int client_sock = accept(server_sock, NULL, NULL);
    handle_client(client_sock);

    // Close client socket and continue to handle next client
    close(client_sock);

    // Close server socket
    close(server_sock);

    return 0;
}