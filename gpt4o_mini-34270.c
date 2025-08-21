//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *client_socket);
void error(const char *msg);
void forward_request(int client_sock, int server_sock);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Error opening socket");
    }

    // Bind socket to the port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }

    // Listen for client connections
    listen(server_sock, 5);
    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept a client connection
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("Error on accept");
        }

        pthread_t thread_id;
        // Create a new thread to handle the client
        pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_sock);
        pthread_detach(thread_id); // Detach the thread
    }

    close(server_sock);
    return 0;
}

void *handle_client(void *client_socket) {
    int client_sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read from the client
    memset(buffer, 0, BUFFER_SIZE);
    bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
        close(client_sock);
        return NULL; // Exit the thread
    }

    // Parse the request
    char method[10], url[256];
    sscanf(buffer, "%s %s", method, url);

    // Extract the hostname and port if specified
    char hostname[256];
    int port = 80; // Default HTTP port
    char *pos = strstr(url, "://");
    if (pos) {
        pos += 3; // Skip "://"
    } else {
        pos = url; // No scheme, assume it starts with hostname
    }
    sscanf(pos, "%[^:/]: %d", hostname, &port);

    // Create a socket to connect to the destination server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Error creating server socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    // Connect to the server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Forward the request to the server
    write(server_sock, buffer, bytes_read);

    // Forward server response back to the client
    forward_request(client_sock, server_sock);

    // Close sockets
    close(server_sock);
    close(client_sock);
    return NULL;
}

void forward_request(int client_sock, int server_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(server_sock, buffer, BUFFER_SIZE)) > 0) {
        write(client_sock, buffer, bytes_read);
    }
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}