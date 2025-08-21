//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Structure to hold the client information
struct client {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
};

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket to a specific address and port
int bind_socket(int sock, struct sockaddr_in *server_addr) {
    if (bind(sock, server_addr, sizeof(*server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to accept an incoming connection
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

// Function to send and receive data through a socket
ssize_t send_receive(int sock, char *message, size_t length) {
    size_t sent = send(sock, message, length, 0);
    if (sent < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
    size_t received = recv(sock, message, length, 0);
    if (received < 0) {
        perror("receive failed");
        exit(EXIT_FAILURE);
    }
    return received;
}

// Function to handle incoming client connections
void handle_client(int sock) {
    char message[BUFFER_SIZE];
    size_t length = recv(sock, message, BUFFER_SIZE, 0);
    if (length < 0) {
        perror("receive failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message from client: %s\n", message);
    send(sock, "Hello, client!", 13, 0);
}

int main() {
    int server_sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };
    bind_socket(server_sock, &server_addr);
    listen_socket(server_sock);

    while (1) {
        int client_sock = accept_socket(server_sock);
        handle_client(client_sock);
        close(client_sock);
    }
    return 0;
}