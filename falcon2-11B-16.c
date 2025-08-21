//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sockfd;
    sockfd = socket(domain, type, protocol);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind a socket to an address
int bind_socket(int sockfd, const struct sockaddr_in *addr) {
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(int)) < 0) {
        perror("setsockopt() failed");
        exit(EXIT_FAILURE);
    }
    return bind(sockfd, (const struct sockaddr *)addr, sizeof(*addr));
}

// Function to send a message over a socket
int send_message(int sockfd, char *message) {
    return send(sockfd, message, strlen(message), 0);
}

// Function to receive a message from a socket
int receive_message(int sockfd, char *buffer, int size) {
    int bytes_received = recv(sockfd, buffer, size, 0);
    if (bytes_received <= 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }
    return bytes_received;
}

// Main function
int main() {
    int server_sockfd, client_sockfd, port_num;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    server_sockfd = create_socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    // Bind socket to an address
    if (bind_socket(server_sockfd, (struct sockaddr *)&server_addr) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening on the socket
    if (listen(server_sockfd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept connection from client
    client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&port_num);
    if (client_sockfd < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    char message[256];
    int bytes_received = receive_message(client_sockfd, message, sizeof(message));
    if (bytes_received <= 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message: %s\n", message);

    // Send message to client
    send_message(client_sockfd, "Hello, client!");

    // Close connections
    close(client_sockfd);
    close(server_sockfd);

    return 0;
}