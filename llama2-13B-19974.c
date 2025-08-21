//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>

#define PORT 8080

// Structure to hold client and server information
struct client_server {
    int sock;  // Socket for client or server
    char address[INET_ADDRSTRLEN];  // Address of client or server
    char message[256];  // Message from client to server or vice versa
};

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock;
    sock = socket(domain, type, protocol);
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
    int new_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (new_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return new_sock;
}

// Function to send and receive messages
int send_recv(int sock, char *message) {
    int sent = send(sock, message, strlen(message), 0);
    if (sent < 0) {
        perror("sending failed");
        exit(EXIT_FAILURE);
    }
    int recv_len = recv(sock, message, 256, 0);
    if (recv_len < 0) {
        perror("receiving failed");
        exit(EXIT_FAILURE);
    }
    return recv_len;
}

// Function to handle client and server connections
void handle_connections(int sock) {
    struct client_server client_server;
    while (1) {
        // Listen for incoming connections
        if (listen_socket(sock) < 0) {
            perror("listening failed");
            exit(EXIT_FAILURE);
        }
        // Accept an incoming connection
        int new_sock = accept_connection(sock);
        if (new_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        // Receive message from client
        char message[256];
        int recv_len = send_recv(new_sock, message);
        if (recv_len < 0) {
            perror("receiving failed");
            exit(EXIT_FAILURE);
        }
        // Print received message
        printf("Received message from client: %s\n", message);
        // Send response to client
        char *response = "Hello, client!";
        int sent = send(new_sock, response, strlen(response), 0);
        if (sent < 0) {
            perror("sending failed");
            exit(EXIT_FAILURE);
        }
        // Close connection
        close(new_sock);
    }
}

int main(int argc, char *argv[]) {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    // Bind socket to port
    bind_socket(sock, PORT);
    // Listen for incoming connections
    listen_socket(sock);
    // Handle connections
    handle_connections(sock);
    return 0;
}