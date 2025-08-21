//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int master_socket, client_socket[MAX_CLIENTS];
    int opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char message[BUFFER_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int count = 0;

    // Create socket
    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket options\n");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(master_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        if ((client_socket[count] = accept(master_socket, (struct sockaddr *)&client_addr[count], (socklen_t*)&addrlen)) < 0) {
            printf("Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client_addr[count].sin_addr), ntohs(client_addr[count].sin_port));

        count++;

        if (count >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            break;
        }
    }

    close(master_socket);

    return 0;
}