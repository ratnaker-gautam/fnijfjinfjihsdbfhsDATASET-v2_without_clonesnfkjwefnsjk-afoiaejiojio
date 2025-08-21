//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define BUFFER_SIZE 1024

// Structure to hold client information
struct client {
    int sock;    // Socket
    char name[50]; // Name of the client
};

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket to a specific address and port
int bind_socket(int sock, struct sockaddr_in serv_addr, socklen_t addrlen) {
    if (bind(sock, (struct sockaddr *)&serv_addr, addrlen) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 5) < 0) {
        perror("Listening failed");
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
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive messages
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s\n", buffer);
}

int main() {
    int sock1, sock2; // Sockets for client and server
    struct sockaddr_in serv_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);

    // Create a socket
    sock1 = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a specific address and port
    bind_socket(sock1, serv_addr, addrlen);

    // Listen for incoming connections
    listen_socket(sock1);

    // Accept an incoming connection
    sock2 = accept_socket(sock1);

    // Send and receive messages
    char message[] = "Welcome to the chat room!";
    send_receive(sock2, message);

    // Close the sockets
    close(sock1);
    close(sock2);

    return 0;
}