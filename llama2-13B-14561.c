//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client {
    int sock;    // Socket descriptor
    char name[50]; // Client name
};

// Function to create a socket
int create_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, char *ip, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip);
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
        perror("Error listening for connections");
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
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to handle client requests
void handle_client(int sock) {
    char buffer[256];
    int bytes_read = read(sock, buffer, 256);

    if (bytes_read < 0) {
        perror("Error reading from client");
        exit(EXIT_FAILURE);
    }

    // Print the client's message
    printf("Client says: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = create_socket();
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a port
    int port = PORT;
    sock = bind_socket(sock, "127.0.0.1", port);
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    sock = listen_socket(sock);
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    int client_sock = accept_connection(sock);
    if (client_sock < 0) {
        exit(EXIT_FAILURE);
    }

    // Handle the client's requests
    handle_client(client_sock);

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}