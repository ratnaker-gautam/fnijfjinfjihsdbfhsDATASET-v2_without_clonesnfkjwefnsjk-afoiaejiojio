//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to print error message and exit the program
void error(const char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}

// Function to receive data from the server
void receive_data(int socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    int bytes_received = recv(socket, buffer, BUFFER_SIZE, 0);

    if (bytes_received <= 0) {
        error("Failed to receive data from the server");
    }

    printf("Received data: %s\n", buffer);
}

// Function to send data to the server
void send_data(int socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    printf("Enter data to send: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    int bytes_sent = send(socket, buffer, strlen(buffer), 0);

    if (bytes_sent <= 0) {
        error("Failed to send data to the server");
    }
}

// Function to handle client connection
void handle_client(int client_socket) {
    send_data(client_socket);
    receive_data(client_socket);
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        error("Failed to create socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error("Failed to bind socket");
    }

    if (listen(server_socket, 5) == -1) {
        error("Failed to listen on socket");
    }

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            error("Failed to accept connection");
        }

        printf("New client connected\n");
        handle_client(client_socket);
    }

    return 0;
}