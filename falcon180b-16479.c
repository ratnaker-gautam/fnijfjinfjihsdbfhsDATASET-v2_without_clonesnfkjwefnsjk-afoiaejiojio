//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 4096

// Function to handle a single client request
void handle_request(int client_socket) {
    char request[MAX_REQUEST_SIZE];
    memset(request, 0, MAX_REQUEST_SIZE);

    // Read the client request
    int bytes_received = recv(client_socket, request, MAX_REQUEST_SIZE, 0);
    if (bytes_received <= 0) {
        close(client_socket);
        return;
    }

    // Echo the request back to the client
    send(client_socket, request, bytes_received, 0);

    // Close the client socket
    close(client_socket);
}

int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        // Handle the client request in a new thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_request, (void *)&client_socket);
    }

    return 0;
}