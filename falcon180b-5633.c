//Falcon-180B DATASET v1.0 Category: Networking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define BACKLOG 10
#define MAX_CLIENTS 10

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(client_addr[0]);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting options on socket\n");
        exit(1);
    }

    // Bind the socket to an address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(atoi(PORT));

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port %s...\n", PORT);

    // Accept a connection
    int new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen);

    if (new_socket < 0) {
        printf("Error accepting connection\n");
        exit(1);
    }

    // Add the new socket to the list of clients
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (client_socket[i] == 0) {
            client_socket[i] = new_socket;
            printf("New client connected: %d\n", i+1);
            break;
        }
    }

    // Send welcome message to client
    char welcome_msg[100] = "Welcome to the server!";
    send(new_socket, welcome_msg, strlen(welcome_msg), 0);

    // Close the server socket
    close(server_socket);

    return 0;
}