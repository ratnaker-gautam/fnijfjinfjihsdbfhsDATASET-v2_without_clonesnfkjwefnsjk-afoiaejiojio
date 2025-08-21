//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUF_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        // Accept a new connection
        if ((max_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t *)&addrlen)) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Add new client to list of clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == -1) {
                client_socket[i] = max_socket;
                break;
            }
        }

        // Notify all clients of new connection
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i]!= -1) {
                send(client_socket[i], "New client connected\n", strlen("New client connected\n"), 0);
            }
        }

        printf("New client connected\n");
    }

    return 0;
}