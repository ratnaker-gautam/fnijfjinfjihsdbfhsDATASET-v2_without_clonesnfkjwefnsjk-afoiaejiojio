//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

// Structure to store client connection information
struct client_info {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
    char username[64];
};

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock;
    sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind a socket to a specific address and port
int bind_socket(int sock, struct sockaddr *addr, socklen_t addrlen) {
    if (bind(sock, addr, addrlen) < 0) {
        perror("Binding failed");
        exit(1);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(1);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_socket(int sock) {
    struct sockaddr client_addr;
    socklen_t client_addrlen = sizeof(client_addr);
    int client_sock = accept(sock, &client_addr, &client_addrlen);
    if (client_sock < 0) {
        perror("Accepting failed");
        exit(1);
    }
    return client_sock;
}

// Function to send and receive data over a socket
ssize_t send_receive(int sock, const void *send_buf, size_t send_len,
                     void *recv_buf, size_t recv_len) {
    ssize_t sent = send(sock, send_buf, send_len, 0);
    if (sent < 0) {
        perror("Sending failed");
        exit(1);
    }
    ssize_t received = recv(sock, recv_buf, recv_len, 0);
    if (received < 0) {
        perror("Receiving failed");
        exit(1);
    }
    return sent;
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        exit(1);
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    };
    socklen_t addrlen = sizeof(server_addr);
    bind_socket(sock, (struct sockaddr *)&server_addr, addrlen);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int client_sock = accept_socket(sock);
    if (client_sock < 0) {
        exit(1);
    }

    // Receive data from the client
    char buffer[BUFFER_SIZE];
    size_t bytes_received = 0;
    while ((bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0)) > 0) {
        // Print the received data
        printf("%s", buffer);
    }

    // Send a response to the client
    char *message = "Hello, client!";
    send_receive(client_sock, message, strlen(message), NULL, 0);

    // Close the socket
    close(client_sock);

    return 0;
}