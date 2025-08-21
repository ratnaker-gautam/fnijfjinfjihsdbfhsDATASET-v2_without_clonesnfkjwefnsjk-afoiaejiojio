//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// Define the maximum size of the request buffer
#define MAX_REQUEST_BUFFER_SIZE 1024

// Define the maximum number of concurrent connections
#define MAX_CONNECTIONS 5

// Define the port number to listen on
#define PORT_NUMBER 8080

// Create a new socket
int create_socket(int port) {
    int socket_fd;
    struct sockaddr_in server_addr;

    // Create a new socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind the socket to the server address
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(socket_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        return -1;
    }

    return socket_fd;
}

// Handle a client connection
void *handle_client(void *arg) {
    int client_fd = (int)arg;
    char request_buffer[MAX_REQUEST_BUFFER_SIZE];
    int bytes_received;

    // Read the request from the client
    bytes_received = recv(client_fd, request_buffer, MAX_REQUEST_BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        close(client_fd);
        return NULL;
    }

    // Parse the request
    char *method = strtok(request_buffer, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Send a response to the client
    char response_buffer[MAX_REQUEST_BUFFER_SIZE];
    sprintf(response_buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");
    send(client_fd, response_buffer, strlen(response_buffer), 0);

    // Close the client connection
    close(client_fd);

    return NULL;
}

int main(int argc, char *argv[]) {
    int socket_fd;
    int client_fd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    pthread_t thread;

    // Create a new socket
    socket_fd = create_socket(PORT_NUMBER);
    if (socket_fd < 0) {
        return -1;
    }

    // Loop forever, handling client connections
    while (1) {
        // Accept a new connection
        client_addr_len = sizeof(client_addr);
        client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client connection
        if (pthread_create(&thread, NULL, handle_client, (void *)client_fd) != 0) {
            perror("pthread_create");
            close(client_fd);
            continue;
        }
    }

    // Close the socket
    close(socket_fd);

    return 0;
}