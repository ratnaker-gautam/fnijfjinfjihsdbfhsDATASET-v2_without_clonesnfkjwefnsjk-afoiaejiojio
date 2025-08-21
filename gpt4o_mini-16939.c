//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 4096
#define LISTEN_PORT 8080

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    
    // Read the client's request
    memset(buffer, 0, BUFFER_SIZE);
    bytes_read = read(client_socket, buffer, BUFFER_SIZE);
    
    if (bytes_read < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    // Extract the URL and the port from the request
    char method[10], url[256], http_version[16];
    sscanf(buffer, "%s %s %s", method, url, http_version);
    
    // By default, use port 80 for HTTP requests
    int port = 80;
    char hostname[256];
    
    // Check for URL format with port
    if (strstr(url, "://")) {
        char* ptr = strstr(url, "://") + 3; // skip over '://'
        char* slash_ptr = strchr(ptr, '/');
        if (slash_ptr) {
            strncpy(hostname, ptr, slash_ptr - ptr);
            hostname[slash_ptr - ptr] = '\0';
        } else {
            strcpy(hostname, ptr);
        }
    } else {
        strcpy(hostname, url);
    }
    
    // Create a socket to connect to the target server
    struct sockaddr_in server_addr;
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_socket < 0) {
        perror("Could not create socket");
        close(client_socket);
        return;
    }

    struct hostent *server = gethostbyname(hostname);
    if (server == NULL) {
        perror("Could not resolve hostname");
        close(client_socket);
        return;
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);
    server_addr.sin_port = htons(port);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Could not connect to server");
        close(client_socket);
        return;
    }

    // Forward the client's request to the server
    write(server_socket, buffer, bytes_read);

    // Read the server's response
    while ((bytes_read = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
        // Send the server's response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Cleanup: close sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket, client_socket;
    struct sockaddr_in proxy_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a TCP socket
    if ((proxy_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create proxy socket");
        exit(EXIT_FAILURE);
    }

    // Define the address and port for the proxy server
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(LISTEN_PORT);

    // Bind the socket
    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Bind failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(proxy_socket, 5) < 0) {
        perror("Listen failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy is running on port %d...\n", LISTEN_PORT);

    // Proxy loop: accept and handle clients
    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue;
        }

        // Handle each client in a separate session
        handle_client(client_socket);
    }

    // Cleanup: Close proxy socket (though this is unreachable in this loop)
    close(proxy_socket);
    return 0;
}