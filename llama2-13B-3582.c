//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client and server information
struct client_info {
    int sock;
    char *address;
    int port;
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
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);
    if (bind(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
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
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_sock = accept(sock, (struct sockaddr *)&client_address, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to handle client requests
void handle_client_request(int sock) {
    char buffer[1024];
    int bytes_read = read(sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Received request: %s\n", buffer);
    // Simulate a statistical delay before responding
    sleep(rand() % 5 + 1);
    char *response = "Hello, client!";
    send(sock, response, strlen(response), 0);
}

// Function to start the server
int start_server() {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    bind_socket(sock, PORT);
    listen_socket(sock);
    printf("Server listening on port %d...\n", PORT);
    while (1) {
        int client_sock = accept_connection(sock);
        handle_client_request(client_sock);
        close(client_sock);
    }
    return 0;
}

int main() {
    start_server();
    return 0;
}