//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUFFER_SIZE 8192
#define PORT 8888

void handle_client(int client_socket);
void forward_request(int client_socket, const char *host, int port);
void parse_request(char *request, char **host, int *port);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);
    
    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client request in a new function
        handle_client(client_socket);
        
        // Close the client socket
        close(client_socket);
    }

    // Cleanup (this will never be reached)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_read;
    char *host;
    int port;

    memset(buffer, 0, sizeof(buffer));
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }
    
    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    parse_request(buffer, &host, &port);
    forward_request(client_socket, host, port);
    
    free(host);
}

void parse_request(char *request, char **host, int *port) {
    char *line = strtok(request, "\n");
    if (line == NULL) return;

    if (strstr(line, "CONNECT") != NULL) {
        sscanf(line, "CONNECT %ms:%d", host, port);
    } else {
        sscanf(line, "GET http://%ms:%d", host, port);
    }

    // Default to port 80 if not specified
    if (*port == 0) {
        *port = 80;
    }
}

void forward_request(int client_socket, const char *host, int port) {
    int server_socket;
    struct sockaddr_in server_addr;
    char request[MAX_BUFFER_SIZE];
    char response[MAX_BUFFER_SIZE];
    int bytes_read;

    // Create a socket to connect to the target host
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);
    
    // Connect to the target host
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to target host failed");
        close(server_socket);
        return;
    }

    // Forward the HTTP request to the target host
    write(server_socket, request, strlen(request));

    // Read the response from the server
    while ((bytes_read = read(server_socket, response, sizeof(response))) > 0) {
        write(client_socket, response, bytes_read);
    }

    close(server_socket);
}