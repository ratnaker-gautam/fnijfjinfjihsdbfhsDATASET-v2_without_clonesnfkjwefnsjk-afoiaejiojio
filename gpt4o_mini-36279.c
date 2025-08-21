//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_DATA_SIZE 1024
#define RESOURCE_PATH "resources/"

void handle_request(int client_socket) {
    char buffer[MAX_DATA_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Server: Failed to read from socket");
        close(client_socket);
        return;
    }

    buffer[bytes_read] = '\0'; // Null-terminate the buffer
    printf("Survivor's Request: %s\n", buffer);

    // Parse the request for the desired resource
    char *resource = strtok(buffer, " ");
    resource = strtok(NULL, " ");

    // If the resource is not /, serve 404 zombie not found
    if (resource == NULL || strcmp(resource, "/") == 0) {
        resource = "/index.html";
    }

    char file_path[MAX_DATA_SIZE] = RESOURCE_PATH;
    strcat(file_path, resource + 1); // Remove leading '/'

    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        // File not found, send 404 response
        const char *not_found_message = "HTTP/1.1 404 Not Found\r\n"
                                        "Content-Type: text/html\r\n"
                                        "Connection: close\r\n"
                                        "\r\n"
                                        "<html><body><h1>404 Not Found</h1>"
                                        "<p>Only shadows remain...</p></body></html>";
        write(client_socket, not_found_message, strlen(not_found_message));
    } else {
        // File found, send 200 response
        const char *ok_message = "HTTP/1.1 200 OK\r\n"
                                 "Content-Type: text/html\r\n"
                                 "Connection: close\r\n"
                                 "\r\n";
        write(client_socket, ok_message, strlen(ok_message));

        char file_buffer[MAX_DATA_SIZE];
        while (fgets(file_buffer, sizeof(file_buffer), file) != NULL) {
            write(client_socket, file_buffer, strlen(file_buffer));
        }
        fclose(file);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Survivor's Server: Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Configure server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Survivor's Server: Unable to bind to port");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Survivor's Server: Unable to listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Survivor's Server: Awaiting requests in this desolate world...\n");

    // Main server loop to accept and process incoming requests
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Survivor's Server: Accept failed");
            continue; // Accept next connection
        }

        printf("A wanderer has approached! Processing request...\n");
        handle_request(client_socket);
    }

    close(server_socket);
    return 0;
}