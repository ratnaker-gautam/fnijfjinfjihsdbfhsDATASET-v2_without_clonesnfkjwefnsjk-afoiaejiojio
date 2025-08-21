//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the client and server information
struct client_server {
    int sock;
    struct sockaddr_in client, server;
};

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind the socket to a specific address and port
void bind_socket(int sock, struct sockaddr_in *addr, int port) {
    memset(addr, 0, sizeof(struct sockaddr_in));
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = INADDR_ANY;
    addr->sin_port = htons(port);
    if (bind(sock, (struct sockaddr *)addr, sizeof(struct sockaddr_in)) < 0) {
        perror("Binding failed");
        exit(1);
    }
}

// Function to listen for incoming connections
void listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (new_sock < 0) {
        perror("Accept failed");
        exit(1);
    }
    return new_sock;
}

// Function to send and receive data between the client and server
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buff[1024];
    recv(sock, buff, 1024, 0);
    printf("%s\n", buff);
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        exit(1);
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    bind_socket(sock, &server, PORT);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int new_sock = accept_connection(sock);
    if (new_sock < 0) {
        exit(1);
    }

    // Create a client and server structure
    struct client_server client_server;
    client_server.sock = new_sock;
    client_server.client = server;

    // Loop until the client sends a "QUIT" message
    char message[1024];
    while (1) {
        // Receive data from the client
        recv(client_server.sock, message, 1024, 0);

        // Print the received message
        printf("Received message: %s\n", message);

        // Send a response back to the client
        send_receive(client_server.sock, "Hello, client!");

        // Check if the client sent a "QUIT" message
        if (strcmp(message, "QUIT") == 0) {
            break;
        }
    }

    // Close the socket
    close(client_server.sock);

    return 0;
}