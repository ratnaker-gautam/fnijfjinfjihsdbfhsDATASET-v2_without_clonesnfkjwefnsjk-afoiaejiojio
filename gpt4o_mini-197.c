//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *client_socket);
void error(const char *msg);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        error("Error opening socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }

    // Listen for incoming connections
    listen(server_fd, 5);
    printf("Proxy server is listening on port %d\n", PORT);

    while (1) {
        // Accept a connection from a client
        client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error on accept");
        }

        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket) != 0) {
            error("Error creating thread");
        }
        
        pthread_detach(thread_id);  // Detach thread to recover resources when it finishes
    }

    close(server_fd);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    char host[256], request[BUFFER_SIZE];
    
    // Read the initial request from the client
    memset(buffer, 0, BUFFER_SIZE);
    int read_size = read(sock, buffer, sizeof(buffer) - 1);
    if (read_size <= 0) {
        close(sock);
        return NULL;
    }

    // Trying to parse the request to extract the host
    sscanf(buffer, "GET http://%[^/]", host);
    char *path = strchr(buffer + 4, '/');  // Find the URL path from the request
    if (path == NULL) {
        strcpy(path, "/");
    }

    // Prepare the target host and path
    char target[512];
    snprintf(target, sizeof(target), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);

    // Open a connection to the target server
    int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_socket < 0) {
        error("Error opening remote socket");
    }
    
    struct sockaddr_in remote_addr;
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(80);  // Assuming HTTP
    remote_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(remote_socket, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) < 0) {
        error("Could not connect to remote server");
    }

    // Forward request to the target server
    write(remote_socket, target, strlen(target));
    
    // Receive response from the target server and send it back to the client
    while ((read_size = read(remote_socket, buffer, sizeof(buffer))) > 0) {
        write(sock, buffer, read_size);
    }

    // Clean up and close sockets
    close(remote_socket);
    close(sock);
    return NULL;
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}