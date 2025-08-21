//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8888
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }
    return sockfd;
}

void start_proxy(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read the HTTP request from the client
    int received = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (received < 0) {
        error("Failed to read from client");
    }

    printf("Received request:\n%s\n", buffer);

    // Extract host and port from request
    char method[10], host[100], path[1000];
    int port = 80; // Default HTTP port
    sscanf(buffer, "%s http://%99[^:/]:%d/%999[^\n]", method, host, &port, path);
    
    if (strstr(buffer, "Host:") != NULL) {
        sscanf(strstr(buffer, "Host: ") + 6, "%99[^\r\n]", host);
    }

    // Create socket to connect to the actual server
    int server_socket = create_socket();
    
    struct sockaddr_in server_addr;
    struct hostent *host_entry = gethostbyname(host);
    if (host_entry == NULL) {
        error("Failed to resolve hostname");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    memcpy(&server_addr.sin_addr.s_addr, host_entry->h_addr, host_entry->h_length);

    // Connect to the actual server
    if (connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Send the request to the server
    write(server_socket, buffer, received);

    // Read the response from the server and send it back to the client
    while ((received = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
        write(client_socket, buffer, received);
    }

    // Close sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket = create_socket();

    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *) &proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Binding failed");
    }

    if (listen(server_socket, 10) < 0) {
        error("Failed to listen");
    }

    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        int client_socket;
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_len);
        if (client_socket < 0) {
            error("Failed to accept client connection");
        }

        printf("Accepted client connection...\n");
        start_proxy(client_socket);
    }

    // Close the main listening socket
    close(server_socket);
    return 0;
}