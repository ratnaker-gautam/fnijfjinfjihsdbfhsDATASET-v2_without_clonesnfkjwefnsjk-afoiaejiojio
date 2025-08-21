//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void serve_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Step 1: Read the request from the client
    int read_bytes = read(client_sock, buffer, sizeof(buffer));
    if (read_bytes < 0) {
        error("Failed to read from client.");
    }

    printf("Request received:\n%s\n", buffer);
    
    // Step 2: Parse the HTTP request
    char method[16], url[256], version[16];
    sscanf(buffer, "%s %s %s", method, url, version);
    
    if (strncmp(method, "GET", 3) != 0) {
        fprintf(stderr, "Only GET requests are supported.\n");
        close(client_sock);
        return;
    }

    // Find the hostname and port
    char *host_start = strstr(url, "//");
    if (host_start) {
        host_start += 2; // Move past '//' 
    } else {
        host_start = url; // There is no '//' in the URL
    }
    
    char *host_end = strchr(host_start, '/');
    int is_custom_port = 0;
    char host[256];
    int port = 80;
    
    if (host_end) {
        strncpy(host, host_start, host_end - host_start);
        host[host_end - host_start] = '\0'; 
    } else {
        strcpy(host, host_start);
    }

    char *port_separator = strchr(host, ':');
    if (port_separator) {
        *port_separator = '\0';
        port = atoi(port_separator + 1);
        is_custom_port = 1;
    }

    // Step 3: Create a socket to connect to the requested server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Failed to create socket.");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported.");
    }

    // Step 4: Connect to the server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed.");
    }

    // Step 5: Forward the request to the target server
    write(server_sock, buffer, read_bytes);

    // Step 6: Read the response from the server
    memset(buffer, 0, BUFFER_SIZE);
    while ((read_bytes = read(server_sock, buffer, BUFFER_SIZE)) > 0) {
        write(client_sock, buffer, read_bytes);
    }

    // Step 7: Cleanup and close sockets
    close(server_sock);
    close(client_sock);
    printf("Connection closed for client.\n");
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    
    // Step 1: Create the proxy server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Unable to create server socket.");
    }

    // Step 2: Setup the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Step 3: Bind the socket to the port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed.");
    }

    // Step 4: Listen for incoming connections
    if (listen(server_sock, 5) < 0) {
        error("Listening failed.");
    }

    printf("Sherlock's HTTP Proxy is running on port %d\n", PORT);
    
    // Step 5: Accept client connections and serve requests
    while ((client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_size)) >= 0) {
        printf("Connection accepted from client.\n");
        serve_client(client_sock);
    }

    // Cleanup
    close(server_sock);
    return 0;
}