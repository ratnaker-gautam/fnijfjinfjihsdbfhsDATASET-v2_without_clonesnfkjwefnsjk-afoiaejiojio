//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client and server information
struct client_server {
    int sock;    // Socket for client or server
    char address[100]; // IP address of client or server
    int port;    // Port number of client or server
};

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock;
    if ((sock = socket(domain, type, protocol)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket
void bind_socket(int sock, struct sockaddr *addr, socklen_t addrlen) {
    if (bind(sock, addr, addrlen) < 0) {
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
int accept_socket(int sock) {
    struct sockaddr client_addr;
    socklen_t client_addrlen = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addrlen);
    return client_sock;
}

// Function to send and receive data
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    recv(sock, message, strlen(message), 0);
}

int main() {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a specific IP and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    bind_socket(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int client_sock = accept_socket(sock);

    // Send and receive data
    char message[] = "Hello, client!";
    send_receive(client_sock, message);

    // Close the socket
    close(client_sock);

    return 0;
}