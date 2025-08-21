//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 100

// Keep track of clients
int clients[MAX_CLIENTS];
int num_clients = 0;

void handle_client(int client_sock);

int main() {
    int server_sock;
    struct sockaddr_in server_addr;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("failed to create socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("failed to bind socket");
        exit(1);
    }

    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("failed to listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        int client_sock;
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_sock < 0) {
            perror("failed to accept connection");
            continue;
        }

        // Add client to list
        clients[num_clients++] = client_sock;

        // Handle client in a separate thread
        handle_client(client_sock);
    }

    close(server_sock);
    return 0;
}

void handle_client(int client_sock) {
    char buffer[1024];
    int n;

    while ((n = read(client_sock, buffer, sizeof(buffer))) > 0) {
        // Broadcast message to all clients
        for (int i = 0; i < num_clients; i++) {
            if (clients[i] != client_sock) {
                write(clients[i], buffer, n);
            }
        }
    }

    close(client_sock);
}