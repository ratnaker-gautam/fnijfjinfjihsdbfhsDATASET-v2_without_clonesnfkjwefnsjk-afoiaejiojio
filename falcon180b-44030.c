//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LEN 1024
#define PORT 8080
#define BACKLOG 10

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[MAX_LINE_LEN];
    while (1) {
        memset(buffer, 0, MAX_LINE_LEN);
        int bytes_received = recv(client_socket, buffer, MAX_LINE_LEN, 0);
        if (bytes_received <= 0) {
            break;
        }
        send(client_socket, buffer, bytes_received, 0);
    }
    close(client_socket);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(2);
    }

    // Listen for incoming connections
    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(3);
    }

    printf("Proxy server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        // Handle client connection in separate thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_client, (void *)client_socket);
    }

    return 0;
}