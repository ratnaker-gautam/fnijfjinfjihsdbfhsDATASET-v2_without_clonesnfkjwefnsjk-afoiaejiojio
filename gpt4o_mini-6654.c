//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *client_socket);
void forward_request(int client_sock, const char *request, const char *destination_ip, int destination_port);
void send_response(int client_sock, const char *response, size_t response_length);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_sock, 5) < 0) {
        perror("Listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server listening on port %d\n", PORT);

    // Accept clients
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Client accept failed");
            continue;
        }
        
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)&client_sock) != 0) {
            perror("Could not create thread");
            continue;
        }

        // Detach the thread so we don't have to join it later
        pthread_detach(thread_id);
    }

    close(server_sock);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int*)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read = read(sock, buffer, sizeof(buffer));

    if (bytes_read < 0) {
        perror("Read failed");
        close(sock);
        return NULL;
    }

    // Extract the destination server from the request (assumes a simple GET request format)
    char method[10], host[100], path[100];
    sscanf(buffer, "%s http://%99[^/]/%99[^\n]", method, host, path);
    
    // Forward request to the destination server
    forward_request(sock, buffer, host, 80);
    close(sock);
    return NULL;
}

void forward_request(int client_sock, const char *request, const char *destination_ip, int destination_port) {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Could not create server socket");
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(destination_port);
    inet_pton(AF_INET, destination_ip, &server_addr.sin_addr);

    // Connect to destination server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to destination server failed");
        close(server_sock);
        return;
    }

    // Send request to destination server
    send(server_sock, request, strlen(request), 0);

    // Receive response from destination server
    char response[BUFFER_SIZE];
    int response_length;
    while ((response_length = recv(server_sock, response, sizeof(response), 0)) > 0) {
        send_response(client_sock, response, response_length);
    }

    close(server_sock);
}

void send_response(int client_sock, const char *response, size_t response_length) {
    send(client_sock, response, response_length, 0);
}