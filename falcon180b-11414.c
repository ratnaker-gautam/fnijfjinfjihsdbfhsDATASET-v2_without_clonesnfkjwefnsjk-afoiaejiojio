//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, client_length;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];

    memset(client_addr, 0, sizeof(client_addr));
    memset(buffer, 0, sizeof(buffer));

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        exit(2);
    }

    // Listen on socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Failed to listen on socket\n");
        exit(3);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        max_socket = 0;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &client_length)) < 0) {
                    printf("Failed to accept connection\n");
                    exit(4);
                }
                printf("Client %d connected\n", i + 1);
                break;
            }
        }

        // Handle incoming messages
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] > 0) {
                memset(buffer, 0, sizeof(buffer));
                if (recv(client_socket[i], buffer, BUFFER_SIZE, 0) > 0) {
                    printf("Client %d sent: %s\n", i + 1, buffer);
                }
            }
        }
    }

    close(server_socket);
    return 0;
}