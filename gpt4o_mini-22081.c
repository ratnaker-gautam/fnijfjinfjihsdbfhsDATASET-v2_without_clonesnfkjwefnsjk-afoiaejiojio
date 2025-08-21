//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("Socket failed");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error("Bind failed");
    
    if (listen(server_fd, 3) < 0)
        error("Listen failed");

    return server_fd;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int n;
    char method[10], url[256], protocol[10];
    char target_host[256];
    int port;

    n = read(client_socket, buffer, BUFFER_SIZE);
    if (n < 0) error("Read Failed");

    sscanf(buffer, "%s %s %s", method, url, protocol);

    // Extract target host and port
    if (strncmp(url, "http://", 7) == 0) {
        sscanf(url + 7, "%[^:]:%d", target_host, &port);
    } else {
        sscanf(url + 7, "%s", target_host);
        port = 80; // Default HTTP port
    }

    // Create a connection to the target server
    int target_socket;
    struct sockaddr_in target_address;

    if ((target_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("Socket creation error");

    target_address.sin_family = AF_INET;
    target_address.sin_port = htons(port);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, target_host, &target_address.sin_addr) <= 0)
        error("Invalid address / Address not supported");

    if (connect(target_socket, (struct sockaddr *)&target_address, sizeof(target_address)) < 0)
        error("Connection to target failed");

    // Forward the request to the target server
    write(target_socket, buffer, n);

    // Read the response from the target server and send it back to the client
    while ((n = read(target_socket, buffer, BUFFER_SIZE)) > 0) {
        write(client_socket, buffer, n);
    }

    close(target_socket);
    close(client_socket);
}

void start_proxy() {
    int server_socket = create_server_socket();
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t addrlen = sizeof(client_address);

    printf("Proxy server started on port %d\n", PORT);
    
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen)) < 0)
            error("Accept failed");
        
        handle_client(client_socket);
    }

    close(server_socket);
}

int main() {
    start_proxy();
    return 0;
}