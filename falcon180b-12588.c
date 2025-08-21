//Falcon-180B DATASET v1.0 Category: Chat server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define BACKLOG 5
#define MAX_CLIENTS 10
#define PORT 8080

int main(int argc, char *argv[]) {
    int master_socket, client_socket[MAX_CLIENTS], client_socket_count = 0;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(struct sockaddr_in);

    // Create socket
    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(int))) {
        printf("Failed to set socket option\n");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(struct sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        printf("Failed to bind socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(master_socket, BACKLOG) < 0) {
        printf("Failed to listen on socket\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        // Accept a new client connection
        if ((client_socket_count >= MAX_CLIENTS) || ((client_socket[client_socket_count] = accept(master_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0)) {
            printf("Failed to accept client connection\n");
            exit(EXIT_FAILURE);
        }

        // Add the new client socket to the array
        client_socket_count++;

        // Notify all clients of the new client
        for (int i = 0; i < client_socket_count; i++) {
            if (client_socket[i]!= master_socket) {
                send(client_socket[i], "New client connected\n", strlen("New client connected\n"), 0);
            }
        }
    }

    return 0;
}