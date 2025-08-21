//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void forward_request(int client_socket, const char *request, const char *host, int port);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        return -1;
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return -1;
    }

    // Listen
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        return -1;
    }
    printf("🎉 Simple HTTP Proxy is running on port %d! 🎉\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        printf("🕺 Connection accepted! Handling client...\n");

        handle_client(client_socket);

        // Close the client socket
        close(client_socket);
        printf("🤗 Client disconnected. Waiting for next connection...\n");
    }

    // Close server socket (this part won't be reached in this code structure)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Receiving request from client
    read_size = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Read failed");
        return;
    }
    
    buffer[read_size] = '\0';
    printf("🌐 Request received:\n%s\n", buffer);

    // Parse the request for the host
    char host[100];
    sscanf(strstr(buffer, "Host: ") + 6, "%s", host);
    printf("🚀 Forwarding request to host: %s\n", host);

    // Forward the request to the target server
    forward_request(client_socket, buffer, host, 80);
}

void forward_request(int client_socket, const char *request, const char *host, int port) {
    int server_socket;
    struct sockaddr_in server_addr;
    char response_buffer[BUFFER_SIZE];
    int bytes;

    // Create a socket for the target server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket for server");
        return;
    }

    // Define the server's address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(server_socket);
        return;
    }

    // Send request to the server
    write(server_socket, request, strlen(request));
    printf("📡 Request forwarded to %s!\n", host);

    // Read the response from the server and send it back to the client
    while ((bytes = read(server_socket, response_buffer, sizeof(response_buffer) - 1)) > 0) {
        response_buffer[bytes] = '\0';
        write(client_socket, response_buffer, bytes);
        printf("🎈 Response sent back to client!\n");
    }

    // Clean up the server socket
    close(server_socket);
    printf("🎊 Finished handling the request from client!\n");
}