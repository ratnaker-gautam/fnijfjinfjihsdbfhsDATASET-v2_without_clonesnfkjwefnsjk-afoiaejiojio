//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Socket structures
typedef struct sockaddr SA;
typedef struct sockaddr_in SA_IN;

// Constants
#define PORT 8080
#define MAX_CONN 5
#define BUF_SIZE 1024

// Function to handle client requests
void handle_client(int client_socket) {
    char buf[BUF_SIZE];
    int n;

    // Read request from client
    n = read(client_socket, buf, BUF_SIZE);
    if (n < 0) {
        perror("read");
        close(client_socket);
        return;
    }

    // Process request
    // ...

    // Send response to client
    n = write(client_socket, buf, strlen(buf));
    if (n < 0) {
        perror("write");
        close(client_socket);
        return;
    }

    // Close client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    SA_IN server_addr, client_addr;
    socklen_t client_addr_len;
    int n;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket to address
    n = bind(server_socket, (SA *)&server_addr, sizeof(server_addr));
    if (n < 0) {
        perror("bind");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for client connections
    n = listen(server_socket, MAX_CONN);
    if (n < 0) {
        perror("listen");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Main loop
    while (1) {
        // Accept client connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (SA *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle client request in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, client_socket);
    }

    // Close server socket
    close(server_socket);

    return EXIT_SUCCESS;
}