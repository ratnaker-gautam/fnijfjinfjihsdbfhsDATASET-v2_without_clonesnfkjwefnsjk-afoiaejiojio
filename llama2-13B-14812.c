//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_LENGTH 1024

// Function to create a socket
int create_socket() {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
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
        perror("Error accepting incoming connection");
        exit(EXIT_FAILURE);
    }

    return client_sock;
}

// Function to send and receive data through a socket
int send_receive(int sock, char *message, int message_len) {
    int bytes_sent = send(sock, message, message_len, 0);
    if (bytes_sent < 0) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_CLIENT_LENGTH];
    int bytes_received = recv(sock, buffer, MAX_CLIENT_LENGTH, 0);
    if (bytes_received < 0) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    return bytes_received;
}

int main() {
    int sock = create_socket();
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    sock = bind_socket(sock, PORT);
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    sock = listen_socket(sock);
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    while (1) {
        int client_sock = accept_connection(sock);
        if (client_sock < 0) {
            exit(EXIT_FAILURE);
        }

        char message[MAX_CLIENT_LENGTH];
        int message_len = sizeof(message);
        int bytes_sent = send_receive(client_sock, message, message_len);
        if (bytes_sent < 0) {
            exit(EXIT_FAILURE);
        }

        printf("Client disconnected\n");
    }

    return 0;
}