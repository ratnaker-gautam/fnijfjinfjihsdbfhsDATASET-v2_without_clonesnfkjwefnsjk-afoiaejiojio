//Falcon-180B DATASET v1.0 Category: Networking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    printf("Starting server...\n");

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
        exit(1);
    }

    // Listen on socket
    if (listen(server_socket, 5) < 0) {
        error_handling("listen failed");
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        // Accept new client
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) < 0) {
            error_handling("accept failed");
            exit(1);
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send welcome message to client
        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        while (recv(client_socket, buffer, BUFFER_SIZE, 0) > 0) {
            printf("Client message: %s\n", buffer);
        }

        // Close client socket
        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}