//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define PORT 8080

// Structure to store client and server information
struct client_server {
    int sock;
    struct sockaddr_in address;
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

// Function to bind a socket to a port
void bind_socket(int sock, int port) {
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);
    int client_sock = accept(sock, (struct sockaddr *)&address, &address_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive data between client and server
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);
}

// Function to create a client and connect to the server
int create_client(int port) {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;
    if (connect(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

int main() {
    // Create a server socket
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    bind_socket(sock, PORT);
    listen_socket(sock);

    // Create a client socket
    int client_sock = create_client(PORT);

    // Send and receive data between client and server
    char message[] = "Hello, client!";
    send_receive(sock, message);
    send_receive(client_sock, message);

    // Close the sockets
    close(sock);
    close(client_sock);

    return 0;
}