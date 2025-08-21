//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void parse_request(char *buffer, char *method, char *url);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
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
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is running on port %d...\n", PORT);

    // Accept and handle clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[10], url[256];
    int bytes_read;

    // Read the request from the client
    memset(buffer, 0, sizeof(buffer));
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }

    // Parse the request method and URL
    parse_request(buffer, method, url);
    printf("Request: %s %s\n", method, url);

    // Create a socket to connect to the target server
    int target_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (target_socket < 0) {
        perror("Target socket creation failed");
        return;
    }

    // Setup target server address
    struct sockaddr_in target_addr;
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(80); // HTTP port
    inet_pton(AF_INET, url, &target_addr.sin_addr);

    // Connect to the target server
    if (connect(target_socket, (struct sockaddr *)&target_addr, sizeof(target_addr)) < 0) {
        perror("Connection to target server failed");
        close(target_socket);
        return;
    }

    // Send the client's request to the target server
    write(target_socket, buffer, bytes_read);

    // Receive the response from the target server
    while ((bytes_read = read(target_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_read); // Send the response back to the client
    }

    close(target_socket);
}

void parse_request(char *buffer, char *method, char *url) {
    sscanf(buffer, "%s %s", method, url);
    if (strstr(url, "http://") != NULL) {
        // Remove "http://" from URL for the address resolution
        char *http_pos = strstr(url, "http://") + strlen("http://");
        strcpy(url, http_pos);
        char *path_pos = strchr(url, '/');
        if (path_pos != NULL) {
            *path_pos = '\0'; // Split into hostname and path
        }
    }
}