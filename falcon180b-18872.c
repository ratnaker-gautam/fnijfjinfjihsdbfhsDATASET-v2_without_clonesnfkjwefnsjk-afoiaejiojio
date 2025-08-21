//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket;
    int client_socket[MAX_CLIENTS];
    int max_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr[MAX_CLIENTS];
    int addr_size;
    int i;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    // Accept incoming connections and handle data transfer
    while (1) {
        max_socket = server_socket;
        for (i = 0; i < MAX_CLIENTS; i++) {
            addr_size = sizeof(client_addr[i]);
            if ((client_socket[i] = accept(server_socket, (struct sockaddr*)&client_addr[i], &addr_size)) > max_socket) {
                max_socket = client_socket[i];
            }
        }

        // Handle data transfer for each client
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] > 0) {
                memset(buffer, 0, BUFFER_SIZE);
                if ((recv(client_socket[i], buffer, BUFFER_SIZE, 0)) > 0) {
                    printf("Received message from client %d: %s\n", i, buffer);
                    send(client_socket[i], buffer, strlen(buffer), 0);
                }
            }
        }
    }

    return 0;
}