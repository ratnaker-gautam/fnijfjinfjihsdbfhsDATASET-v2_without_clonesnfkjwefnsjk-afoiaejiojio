//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8888
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Error creating socket");
    }
    printf("Socket created successfully!\n");

    // Setting up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any address
    server_addr.sin_port = htons(PORT); // Set port number

    // Binding socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error binding socket");
    }
    printf("Socket bound successfully to port %d!\n", PORT);

    // Listening for incoming connections
    if (listen(server_fd, 5) < 0) {
        error("Error listening on socket");
    }
    printf("Proxy is listening on port %d...\n", PORT);

    while (1) {
        // Accepting client connections
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            error("Error accepting connection");
        }
        printf("Accepted a new client connection!\n");

        // Read the request from the client
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (bytes_read < 0) {
            error("Error reading from client");
        }
        printf("Received request:\n%s\n", buffer);

        // Extract the host and the port from the request
        char method[10], host[100], path[100];
        int port = 80; // Default port for HTTP
        sscanf(buffer, "%s %s", method, path);

        // Check if there is a host header
        char *host_header = strstr(buffer, "Host: ");
        if (host_header) {
            sscanf(host_header, "Host: %s", host);
            char *port_pos = strchr(host, ':'); // Check for custom port
            if (port_pos) {
                port = atoi(port_pos + 1);
                *port_pos = '\0'; // Nullify the ':' for host extraction
            }
        }
        printf("Forwarding request to host: %s on port %d\n", host, port);

        // Create a socket for forwarding the request
        int server_sock;
        if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            error("Error creating server socket");
        }

        // Set up server address structure for forwarding
        struct sockaddr_in forward_addr;
        memset(&forward_addr, 0, sizeof(forward_addr));
        forward_addr.sin_family = AF_INET;
        forward_addr.sin_port = htons(port);
        if (inet_pton(AF_INET, host, &forward_addr.sin_addr) <= 0) {
            error("Invalid address/ address not supported");
        }

        // Connect to the server
        if (connect(server_sock, (struct sockaddr *)&forward_addr, sizeof(forward_addr)) < 0) {
            error("Connection to server failed");
        }
        printf("Connected to server!\n");

        // Forward the request to the server
        write(server_sock, buffer, bytes_read);
        printf("Request forwarded successfully!\n");

        // Read the response from the server
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = read(server_sock, buffer, BUFFER_SIZE - 1);
        if (bytes_received < 0) {
            error("Error reading from server");
        }
        printf("Received response from server:\n%s\n", buffer);

        // Send the response back to the client
        write(client_fd, buffer, bytes_received);
        printf("Response sent back to the client!\n");

        // Close the sockets
        close(server_sock);
        close(client_fd);
        printf("Connection to client closed. Waiting for new connection...\n\n");
    }

    // Close the server socket
    close(server_fd);
    return 0;
}