//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the client's request
    int bytes_received = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_received < 0) {
        error("Error reading from socket");
    }

    // Assuming the first line contains the request line
    char method[16], url[256], protocol[16];
    sscanf(buffer, "%s %s %s", method, url, protocol);
    
    // Parse the URL to extract hostname and port
    char host[256];
    int port = 80;  // Default HTTP port
    char *host_start = strstr(url, "//");
    if (host_start) {
        host_start += 2; // Skip the "//"
        char *host_end = strchr(host_start, '/');
        if (host_end) {
            strncpy(host, host_start, host_end - host_start);
            host[host_end - host_start] = '\0';
        } else {
            strcpy(host, host_start);
        }
        
        // Check for port in hostname
        char *port_pos = strchr(host, ':');
        if (port_pos) {
            *port_pos = '\0'; // Null terminate at port
            port = atoi(port_pos + 1);
        }
    } else {
        error("Malformed URL");
    }

    // Set up a socket to connect to the target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Failed to create socket");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Send the client's request to the target server
    write(server_socket, buffer, bytes_received);

    // Read the server's response
    while ((bytes_received = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
        // Send the server's response back to the client
        write(client_socket, buffer, bytes_received);
    }

    if (bytes_received < 0) {
        error("Error reading from server socket");
    }

    // Close the sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        error("Failed to create proxy socket");
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    if (bind(proxy_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Binding failed");
    }

    if (listen(proxy_socket, 5) < 0) {
        error("Listening failed");
    }

    printf("Proxy server running on port %d...\n", PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(proxy_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Accepting connection failed");
        }
        
        printf("Accepted connection from %s\n", inet_ntoa(client_addr.sin_addr));
        
        handle_client(client_socket);
    }

    close(proxy_socket);
    return 0;
}