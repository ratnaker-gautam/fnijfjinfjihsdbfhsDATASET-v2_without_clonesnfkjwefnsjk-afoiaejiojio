//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    char *message;
    int bytes_received;
    int i;

    // Initialize server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error binding socket\n");
        exit(1);
    }

    // Listen on server socket
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        fprintf(stderr, "Error listening on socket\n");
        exit(1);
    }

    printf("Server is running on port %d\n", PORT);

    // Accept client connections
    while (1) {
        addrlen = sizeof(client_addr[0]);
        if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) == -1) {
            fprintf(stderr, "Error accepting connection\n");
            exit(1);
        }

        printf("Client connected on socket %d\n", client_socket[0]);

        // Send welcome message to client
        message = "Welcome to the medieval chat server!";
        bytes_received = send(client_socket[0], message, strlen(message), 0);

        // Loop through all connected clients and send message
        for (i = 1; i < MAX_CLIENTS; i++) {
            if (client_socket[i]!= -1) {
                message = "A new client has joined the chat!";
                send(client_socket[i], message, strlen(message), 0);
            }
        }
    }

    return 0;
}