//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 4096
#define PORT 8888
#define MAX_CLIENTS 10

void *handle_client(void *client_socket);
void forward_request(int client_socket, const char *host, int port, const char *data);
void parse_request(char *request, char *host, int *port, char *path);

int main() {
    int server_socket, client_socket, *new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_socket, MAX_CLIENTS);
    printf("Multiplayer HTTP Proxy is running on port %d...\n", PORT);

    // Accept incoming connections and create a thread for each client
    while ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len))) {
        pthread_t thread;
        new_sock = malloc(sizeof(int));
        *new_sock = client_socket;
        if (pthread_create(&thread, NULL, handle_client, (void *)new_sock) != 0) {
            perror("Thread creation failed");
        }
        pthread_detach(thread);
    }

    if (client_socket < 0) {
        perror("Accept failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    free(client_socket);
    
    char buffer[BUFFER_SIZE];
    char host[256];
    char path[256];
    int port;

    // Read the request from the client
    memset(buffer, 0, BUFFER_SIZE);
    read(sock, buffer, BUFFER_SIZE - 1);

    printf("Request received:\n%s\n", buffer);

    // Parse the request to get the host and path
    parse_request(buffer, host, &port, path);

    // Forward the client's request to the destination host
    forward_request(sock, host, port, buffer);

    // Close the socket
    close(sock);
    return NULL;
}

void forward_request(int client_socket, const char *host, int port, const char *data) {
    int server_socket;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket to connect to the target server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return;
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(server_socket);
        return;
    }

    // Send the data to the server
    write(server_socket, data, strlen(data));

    // Read the response from the server
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_read = read(server_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read > 0) {
        // Send the response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Close the connection
    close(server_socket);
}

void parse_request(char *request, char *host, int *port, char *path) {
    sscanf(request, "GET http://%255[^:]:%d/%255s", host, port, path);
    if (*port == 0) {
        *port = 80;  // Default to HTTP port
    }
}