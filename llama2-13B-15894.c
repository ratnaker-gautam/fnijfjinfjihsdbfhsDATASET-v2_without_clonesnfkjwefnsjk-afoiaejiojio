//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4567

// Structure to hold client information
struct client {
    int sock;
    char name[50];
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
int bind_socket(int sock, int port) {
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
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
int accept_connection(int sock) {
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    int cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (cli_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return cli_sock;
}

// Function to handle client requests
void handle_client(int sock) {
    char buffer[256];
    int bytes_read = read(sock, buffer, 256);
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Client said: %s\n", buffer);
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);
}

int main() {
    int server_sock = create_socket(AF_INET, SOCK_STREAM, 0);
    bind_socket(server_sock, PORT);
    listen_socket(server_sock);

    while (1) {
        int cli_sock = accept_connection(server_sock);
        handle_client(cli_sock);
        close(cli_sock);
    }
    return 0;
}