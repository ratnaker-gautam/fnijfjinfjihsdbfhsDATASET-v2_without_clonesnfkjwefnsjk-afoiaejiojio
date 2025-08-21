//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Function to print error message and exit the program
void error(char *message) {
    perror(message);
    exit(1);
}

// Function to create a new socket
int create_socket(int domain, int type, int protocol) {
    int sock = socket(domain, type, protocol);
    if (sock == -1) {
        error("socket() failed");
    }
    return sock;
}

// Function to bind a socket to an address and port
int bind_socket(int sock, struct sockaddr *addr, socklen_t addr_len) {
    int ret = bind(sock, addr, addr_len);
    if (ret == -1) {
        error("bind() failed");
    }
    return ret;
}

// Function to listen on a socket
int listen_socket(int sock) {
    int ret = listen(sock, MAX_CLIENTS);
    if (ret == -1) {
        error("listen() failed");
    }
    return ret;
}

// Function to accept a connection on a socket
int accept_socket(int sock, struct sockaddr *addr, socklen_t *addr_len) {
    int ret = accept(sock, addr, addr_len);
    if (ret == -1) {
        error("accept() failed");
    }
    return ret;
}

// Function to send data on a socket
int send_socket(int sock, const char *buf, int len) {
    int ret = send(sock, buf, len, 0);
    if (ret == -1) {
        error("send() failed");
    }
    return ret;
}

// Function to receive data on a socket
int recv_socket(int sock, char *buf, int len) {
    int ret = recv(sock, buf, len, 0);
    if (ret == -1) {
        error("recv() failed");
    }
    return ret;
}

// Function to close a socket
int close_socket(int sock) {
    int ret = close(sock);
    if (ret == -1) {
        error("close() failed");
    }
    return ret;
}

// Function to handle a single client connection
void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int len;

    // Send welcome message to client
    send_socket(client_sock, "Welcome to the server!\n", 24);

    // Receive data from client
    while ((len = recv_socket(client_sock, buffer, BUFFER_SIZE)) > 0) {
        // Echo received data back to client
        send_socket(client_sock, buffer, len);
    }

    // Close client socket
    close_socket(client_sock);
}

int main() {
    int server_sock;
    struct sockaddr_in server_addr;

    // Create socket
    server_sock = create_socket(AF_INET, SOCK_STREAM, 0);

    // Set server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address and port
    bind_socket(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen on socket
    listen_socket(server_sock);

    printf("Server listening on port 8080\n");

    // Accept client connections
    while (1) {
        int client_sock;
        socklen_t addr_len;

        // Accept connection
        client_sock = accept_socket(server_sock, (struct sockaddr *)&server_addr, &addr_len);

        // Handle client connection
        handle_client(client_sock);
    }

    return 0;
}