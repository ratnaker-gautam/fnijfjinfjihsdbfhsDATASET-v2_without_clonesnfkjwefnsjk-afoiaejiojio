//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024

// Function to handle client requests
void handle_client_request(int client_socket) {
    char request_buffer[BUFFER_SIZE];
    bzero(request_buffer, BUFFER_SIZE);

    // Read client request
    ssize_t bytes_received = recv(client_socket, request_buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        perror("Error receiving request");
        exit(1);
    }

    printf("Received request: %s\n", request_buffer);

    // Forward request to server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }

    send(server_socket, request_buffer, strlen(request_buffer), 0);

    // Read server response
    char response_buffer[BUFFER_SIZE];
    bzero(response_buffer, BUFFER_SIZE);

    ssize_t bytes_received_server = recv(server_socket, response_buffer, BUFFER_SIZE, 0);
    if (bytes_received_server <= 0) {
        perror("Error receiving response from server");
        exit(1);
    }

    printf("Received response from server: %s\n", response_buffer);

    // Forward server response to client
    send(client_socket, response_buffer, strlen(response_buffer), 0);

    close(server_socket);
}

// Function to handle multiple client requests
void handle_client_requests(int server_socket) {
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting client request");
            exit(1);
        }

        printf("Accepted client request on socket %d\n", client_socket);

        handle_client_request(client_socket);

        close(client_socket);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server_socket, 10) == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Listening for requests on port 8080\n");

    handle_client_requests(server_socket);

    close(server_socket);

    return 0;
}