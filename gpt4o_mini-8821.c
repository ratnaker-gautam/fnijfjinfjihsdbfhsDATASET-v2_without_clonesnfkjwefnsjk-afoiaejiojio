//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *socket_desc);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Setup address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                  (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted...\n");

        // Create a thread for handling the client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)(intptr_t)new_socket) != 0) {
            perror("Could not create thread");
        }
        pthread_detach(client_thread); // Detach thread to avoid memory leak
    }

    return 0;
}

void *handle_client(void *socket_desc) {
    int sock = (int)(intptr_t)socket_desc;
    char buffer[BUFFER_SIZE] = {0};
    char *http_response;
    int bytes_read;

    bytes_read = read(sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(sock);
        return NULL;
    }

    printf("Request received:\n%s\n", buffer);

    char method[10], host[100], path[100];
    sscanf(buffer, "%s http://%s %[^\n]", method, host, path);

    printf("Parsed Method: %s\nHost: %s\nPath: %s\n", method, host, path);

    // Redirecting to the actual server
    int server_sock;
    struct sockaddr_in server_address;

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        close(sock);
        return NULL;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80); // HTTP default port

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, host, &server_address.sin_addr) <= 0) {
        perror("Invalid address");
        close(sock);
        return NULL;
    }

    // Connect to the actual web server
    if (connect(server_sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to server failed");
        close(sock);
        return NULL;
    }

    // Forward the request to the server
    send(server_sock, buffer, bytes_read, 0);

    // Read response from the server and send it back to the client
    while ((bytes_read = recv(server_sock, buffer, BUFFER_SIZE, 0)) > 0) {
        send(sock, buffer, bytes_read, 0);
    }

    // Close sockets
    close(server_sock);
    close(sock);
    printf("Connection closed.\n");

    return NULL;
}