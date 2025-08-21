//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_sock)
{
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read request from client
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0)
        error("Error reading from client socket");

    // Parse the request line
    char method[16], host[256], path[256];
    sscanf(buffer, "%s http://%255[^/]%255s", method, host, path);
    
    // Create a TCP socket for the remote server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0)
        error("Error opening socket");

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example IP for example.com

    // Connect to the server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Connection to server failed");

    // Forward the request to the server
    write(server_sock, buffer, bytes_read);

    // Buffer for server response
    memset(buffer, 0, BUFFER_SIZE);

    // Read the response from the server
    while ((bytes_read = read(server_sock, buffer, BUFFER_SIZE - 1)) > 0) {
        // Send the response back to client
        write(client_sock, buffer, bytes_read);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Close the sockets
    close(server_sock);
    close(client_sock);
}

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a TCP socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0)
        error("Error opening socket");

    // Setup the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any available interface
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Binding failed");

    // Listen for incoming connections
    listen(server_sock, 5);
    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0)
            error("Failed to accept connection");

        printf("Accepted new connection...\n");
        handle_client(client_sock);
    }

    close(server_sock);
    return 0;
}