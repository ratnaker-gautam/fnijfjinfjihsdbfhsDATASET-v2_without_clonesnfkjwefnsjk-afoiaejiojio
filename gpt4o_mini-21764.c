//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8888
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void forward_request(int client_sock, int server_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Receiving request from the client
    bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        error("Receive failed");
    }

    // Sending request to the server
    send(server_sock, buffer, bytes_received, 0);

    // Receiving response from the server
    while ((bytes_received = recv(server_sock, buffer, sizeof(buffer), 0)) > 0) {
        // Forward the response to the client
        send(client_sock, buffer, bytes_received, 0);
    }
}

int main() {
    int proxy_sock, client_sock, server_sock;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    socklen_t client_len = sizeof(client_addr);
    char request_buffer[BUFFER_SIZE];
    
    // Create a socket for the proxy
    proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        error("ERROR opening socket");
    }

    // Setup proxy address structure
    bzero((char *)&proxy_addr, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_sock, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("ERROR on binding");
    }

    // Listen for incoming connections
    listen(proxy_sock, 5);
    printf("Proxy server running on port %d...\n", PORT);

    while (1) {
        // Accept a connection from a client
        client_sock = accept(proxy_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("ERROR on accept");
        }

        // Read the request from the client
        bzero(request_buffer, sizeof(request_buffer));
        read(client_sock, request_buffer, sizeof(request_buffer) - 1);
        
        // Get the target server and port from the request
        char method[16], url[256], version[16];
        sscanf(request_buffer, "%s %s %s", method, url, version);
        printf("Request received: %s %s %s\n", method, url, version);

        // Extract the hostname and port from the URL
        char host[128];
        int port = 80; // Default HTTP port
        sscanf(url, "http://%127[^:/]:%d", host, &port);
        
        // Connect to the target server
        server_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (server_sock < 0) {
            error("ERROR opening socket for server");
        }
        
        // Setup server address structure
        bzero((char *)&server_addr, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = inet_addr(host);
        
        // Connect to the server
        if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            error("ERROR connecting to server");
        }

        // Forward the request from client to server
        forward_request(client_sock, server_sock);

        // Close sockets
        close(server_sock);
        close(client_sock);
        printf("Connection closed.\n");
    }

    // Close the proxy socket when done (though unreachable in this loop)
    close(proxy_sock);
    return 0;
}