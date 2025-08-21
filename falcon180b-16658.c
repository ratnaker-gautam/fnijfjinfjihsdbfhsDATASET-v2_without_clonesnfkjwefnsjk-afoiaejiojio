//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

int main() {
    int server_socket;
    int client_socket[MAX_CLIENTS];
    int max_clients = 0;
    int opt = 1;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr[MAX_CLIENTS];
    int addrlen;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        addrlen = sizeof(client_addr[max_clients]);
        if ((client_socket[max_clients] = accept(server_socket, (struct sockaddr *)&client_addr[max_clients], &addrlen)) < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client_addr[max_clients].sin_addr), ntohs(client_addr[max_clients].sin_port));

        if (max_clients == MAX_CLIENTS - 1) {
            printf("Maximum number of clients reached\n");
        } else {
            max_clients++;
        }
    }

    return 0;
}