//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the client and server information
struct client_info {
    char *name;
    char *message;
};

// Function to create a socket
int create_socket() {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind the socket to a specific port
int bind_socket(int sock, struct sockaddr_in server_addr) {
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to handle client requests
void handle_client(int sock, struct client_info *client_info) {
    char buffer[1024];
    int bytes_recv = recv(sock, buffer, 1024, 0);
    if (bytes_recv < 0) {
        perror("Recv failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message from client: %s\n", buffer);
    client_info->message = buffer;
}

// Function to handle server responses
void handle_server(int sock, struct client_info *client_info) {
    char buffer[1024];
    sprintf(buffer, "Greetings, brave knight! %s", client_info->message);
    int bytes_sent = send(sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }
    printf("Server response sent to client: %s\n", buffer);
}

int main() {
    int sock = create_socket();
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to a specific port
    bind_socket(sock, server_addr);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int client_sock = accept_connection(sock);

    // Create a client information structure
    struct client_info client_info;

    // Handle client requests
    handle_client(client_sock, &client_info);

    // Handle server responses
    handle_server(sock, &client_info);

    // Close the socket
    close(sock);

    return 0;
}