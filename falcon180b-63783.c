//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

// Function to send a message to the client
void send_message(int client_socket, char *message) {
    send(client_socket, message, strlen(message), 0);
}

// Function to receive a message from the client
char *receive_message(int client_socket) {
    char buffer[MAX_LINE];
    memset(buffer, 0, MAX_LINE);
    recv(client_socket, buffer, MAX_LINE, 0);
    return strdup(buffer);
}

// Function to handle a client connection
void handle_client(int client_socket) {
    char *message = receive_message(client_socket);
    if (message!= NULL) {
        printf("Client message: %s\n", message);
        send_message(client_socket, "Server response");
    } else {
        printf("Client disconnected\n");
    }
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(2);
    }

    // Listen for connections
    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(3);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept a client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, NULL)) == -1) {
            printf("Error accepting connection\n");
            exit(4);
        }

        // Handle client in a separate thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_client, (void *)&client_socket);
    }

    return 0;
}