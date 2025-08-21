//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];

    // Read request from the client
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);

    // A simple HTML response
    const char *response =
        RESPONSE_HEADER
        "<html><head><title>Simple Web Server</title></head>"
        "<body><h1>Welcome to my simple web server!</h1>"
        "<p>This is a response from the server.</p>"
        "</body></html>";

    // Send response back to client
    write(sock, response, strlen(response));

    // Close the client socket
    close(sock);
    printf("Client disconnected.\n");
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    pthread_t tid;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // All interfaces
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Loop to accept incoming connections
    while (1) {
        // Accept a client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Accepted a new connection.\n");

        // Create a new thread to handle the client
        if (pthread_create(&tid, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
        
        // Detach thread to handle itself
        pthread_detach(tid);
    }

    // Close the server socket
    close(server_fd);
    return 0;
}