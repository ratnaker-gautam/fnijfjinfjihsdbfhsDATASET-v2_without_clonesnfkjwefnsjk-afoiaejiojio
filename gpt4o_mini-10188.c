//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Receive data from the client
    memset(buffer, 0, sizeof(buffer));
    bytes_received = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_received < 0) {
        perror("recv failed");
        close(client_sock);
        return;
    }

    // Log the request for debugging purposes
    printf("Received request:\n%s\n", buffer);

    // Check for HTTP GET method in the request
    if (strstr(buffer, "GET") == NULL) {
        const char *response = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
        send(client_sock, response, strlen(response), 0);
    } else {
        // Create a simple HTML response
        const char *response_template =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n\r\n"
            "<html>"
            "<head><title>My Secure HTTP Server</title></head>"
            "<body><h1>Hello, World!</h1></body>"
            "</html>";

        // Send HTTP response
        send(client_sock, response_template, strlen(response_template), 0);
    }

    // Clean up
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_sock, BACKLOG) < 0) {
        perror("listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Main loop to accept and handle clients
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue; // Handle error and continue accepting more clients
        }

        // Handle the client in a separate function
        handle_client(client_sock);
    }

    // Clean-up
    close(server_sock);
    return 0;
}