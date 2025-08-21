//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void *handle_client(void *client_socket);
void error(const char *msg);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket creation failed");
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }

    if (listen(server_fd, 3) < 0) {
        error("Listen failed");
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("Accept failed");
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket) != 0) {
            error("Thread creation failed");
        }
        pthread_detach(thread_id); // Optional: we detach the thread so we do not need to join later
    }

    close(server_fd);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    // Read the request from the client
    if ((bytes_read = read(client_socket, buffer, BUFFER_SIZE)) <= 0) {
        close(client_socket);
        return NULL;
    }

    // Process the HTTP request and find the target host
    char method[10], url[256], protocol[10];
    sscanf(buffer, "%s %s %s", method, url, protocol);
    
    char hostname[256];
    int port = 80; // Default port for HTTP
    sscanf(url + 7, "%255[^:/]", hostname); // Skips "http://"
    
    char *port_pos = strchr(hostname, ':');
    if (port_pos) {
        *port_pos = '\0';
        port = atoi(port_pos + 1);
    }

    printf("Request for: %s, Host: %s, Port: %d\n", url, hostname, port);

    // Create a socket to the target server
    int server_socket;
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket to server creation failed");
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    
    if (inet_pton(AF_INET, hostname, &server_address.sin_addr) <= 0) {
        error("Invalid address for server");
    }

    if (connect(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("Connection to server failed");
    }

    // Forward the request to the server
    send(server_socket, buffer, bytes_read, 0);

    // Read the server's response and send it back to the client
    while ((bytes_read = recv(server_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        send(client_socket, buffer, bytes_read, 0);
    }

    close(server_socket);
    close(client_socket);
    return NULL;
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}