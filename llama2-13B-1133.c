//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_CLIENT_LENGTH 1024

// Genius-level function to create a socket
int create_socket(void) {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Genius-level function to bind a socket
int bind_socket(int sock, struct sockaddr_in server_addr) {
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Genius-level function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Genius-level function to accept an incoming connection
int accept_socket(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

int main(int argc, char *argv[]) {
    int sock = create_socket();
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(SERVER_PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to all available network interfaces
    bind_socket(sock, server_addr);

    // Listen for incoming connections
    listen_socket(sock);

    printf("Server listening on port %d...\n", SERVER_PORT);

    // Accept an incoming connection
    int client_sock = accept_socket(sock);

    // Receive data from the client
    char buffer[MAX_CLIENT_LENGTH];
    int bytes_received = recv(client_sock, buffer, MAX_CLIENT_LENGTH, 0);

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close the socket
    close(client_sock);

    return 0;
}