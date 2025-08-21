//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8888
#define BUFFER_SIZE 8192

void *handle_client(void *client_socket);
void error(const char *msg);
void forward_request(int client_sock, int server_sock);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("ERROR opening socket");
    }

    // Bind socket to port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR on binding");
    }

    // Start listening for incoming connections
    listen(server_sock, 5);
    printf("Proxy server listening on port %d\n", PORT);

    while (1) {
        // Accept a new client connection
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("ERROR on accept");
        }
        
        printf("Accepted a new client connection\n");

        // Create a new thread for each client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_sock) != 0) {
            close(client_sock);
            error("ERROR creating thread");
        }
        
        pthread_detach(thread_id); // Detach the thread to free resources after execution
    }

    close(server_sock);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    
    // Read the client's request
    ssize_t n = read(sock, buffer, sizeof(buffer));
    if (n < 0) {
        perror("ERROR reading from socket");
        close(sock);
        return NULL;
    }

    // Check for empty request
    if (n == 0) {
        close(sock);
        return NULL;
    }

    // Parse the request header
    char method[8], url[256];
    sscanf(buffer, "%s %s", method, url);
    printf("Received request: %s %s\n", method, url);

    // Extract the host and port from the URL
    char host[256];
    int port = 80; // Default HTTP port
    sscanf(url, "http://%255[^:]:%d", host, &port) == 2 || sscanf(url, "http://%255[^/]", host) == 1;

    // Create a socket to the target server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("ERROR opening socket to target");
        close(sock);
        return NULL;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting to target server");
        close(server_sock);
        close(sock);
        return NULL;
    }

    // Forward the request to the target server
    write(server_sock, buffer, n);
    forward_request(sock, server_sock);

    // Clean up
    close(server_sock);
    close(sock);
    return NULL;
}

void forward_request(int client_sock, int server_sock) {
    char buffer[BUFFER_SIZE];
    ssize_t n;
    
    // Receive the response from the server
    while ((n = read(server_sock, buffer, sizeof(buffer))) > 0) {
        // Send the response back to the client
        write(client_sock, buffer, n);
    }
}

void error(const char *msg) {
    perror(msg);
    exit(1);
}