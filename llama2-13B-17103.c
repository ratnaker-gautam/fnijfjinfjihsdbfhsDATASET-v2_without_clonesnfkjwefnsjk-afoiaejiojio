//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define PORT 8080

// Structure to hold client and server information
struct client_server {
    int sock;   // Socket for communication
    char name[50]; // Name of the client/server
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
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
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

// Function to send and receive data between client and server
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a port
    int port = PORT;
    if (bind_socket(sock, port) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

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

    // Create a client and server structure
    struct client_server client_server;
    client_server.sock = new_sock;
    strcpy(client_server.name, "Client");

    // Loop until the client sends a message to the server
    while (1) {
        // Send a message from the client to the server
        char message[] = "Hello, Server!";
        send_receive(client_server.sock, message);

        // Receive a message from the server to the client
        char buffer[1024];
        recv(client_server.sock, buffer, 1024, 0);
        printf("Received message from Server: %s\n", buffer);
    }

    // Close the socket
    close(client_server.sock);

    return 0;
}