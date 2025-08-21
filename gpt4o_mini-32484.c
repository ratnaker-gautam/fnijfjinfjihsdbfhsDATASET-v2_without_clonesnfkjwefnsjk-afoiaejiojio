//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8888
#define BUFFER_SIZE 4096

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer));
    
    if (bytes_read <= 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }

    // Find the end of the HTTP request
    char *req_end = strstr(buffer, "\r\n");
    if (req_end == NULL) {
        write(client_socket, "HTTP/1.1 400 Bad Request\r\n\r\n", 30);
        close(client_socket);
        return;
    }

    // Extract the first line of the request
    *req_end = '\0';
    printf("Request: %s\n", buffer); // Display Request

    // Parsing the request (very basic)
    char method[10], url[256];
    sscanf(buffer, "%s %s", method, url);

    // Initialize the destination
    char host[256];
    char *url_start = strstr(url, "//");
    if (url_start) {
        url_start += 2; // Move past 'http://'
        sscanf(url_start, "%[^/]", host);
    } else {
        close(client_socket);
        return;
    }

    // Prepare the connect request to the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Using localhost for demo

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(client_socket);
        return;
    }

    // Forwarding the request to the destination
    write(server_socket, buffer, bytes_read);

    // Read the response from the server
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_read);
    }

    // Closing sockets
    close(server_socket);
    close(client_socket);
    printf("Request and Response processed successfully!\n");
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (proxy_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Binding failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(proxy_socket, 10) < 0) {
        perror("Listening failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is running on port %d...\n", PORT);
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_len);

        if (client_socket < 0) {
            perror("Accepting connection failed");
            continue; // Accepting the next client
        }
        
        printf("Incoming request from client...\n");
        handle_request(client_socket);
    }
    
    close(proxy_socket);
    return 0;
}