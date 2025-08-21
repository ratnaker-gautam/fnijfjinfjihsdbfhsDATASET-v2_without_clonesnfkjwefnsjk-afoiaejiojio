//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *client_socket);
void send_response_to_client(int client_socket, const char *response, size_t response_length);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Surprise! Simple HTTP Proxy is up and running on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Client accept failed");
            continue;
        }

        printf("A new client has connected!\n");

        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(long)client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
            continue;
        }
        // Detach the thread so we do not have to join it later
        pthread_detach(thread_id);
    }

    // Close the server socket (unreachable code in this example)
    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (int)(long)client_socket;
    char buffer[BUFFER_SIZE];
    char method[10], url[256], path[256];
    char hostname[256], port[6] = "80";
    
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the request from the client
    ssize_t length = read(sock, buffer, BUFFER_SIZE - 1);
    if (length <= 0) {
        perror("Failed to read from client");
        close(sock);
        return NULL;
    }

    sscanf(buffer, "%s http://%[^/]%s", method, hostname, path);
    printf("Received %s request for: http://%s%s\n", method, hostname, path);

    // Create a socket to the destination server
    int dest_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (dest_socket < 0) {
        perror("Failed to create socket for the destination server");
        close(sock);
        return NULL;
    }

    // Prepare sockaddr_in for the destination server
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(atoi(port));
    inet_pton(AF_INET, hostname, &dest_addr.sin_addr);

    // Connect to the destination server
    if (connect(dest_socket, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
        perror("Failed to connect to destination server");
        close(dest_socket);
        close(sock);
        return NULL;
    }

    // Forward the request to the destination server
    write(dest_socket, buffer, length);
    printf("Forwarded request to %s\n", hostname);

    // Read the response from the destination server and send it back to the client
    while ((length = read(dest_socket, buffer, BUFFER_SIZE - 1)) > 0) {
        send_response_to_client(sock, buffer, length);
    }

    // Close the sockets
    printf("Closing client connection...\n");
    close(dest_socket);
    close(sock);
    return NULL;
}

void send_response_to_client(int client_socket, const char *response, size_t response_length) {
    ssize_t total_sent = 0;
    while (total_sent < response_length) {
        ssize_t sent = send(client_socket, response + total_sent, response_length - total_sent, 0);
        if (sent < 0) {
            perror("Failed to send response to client");
            break;
        }
        total_sent += sent;
    }
}