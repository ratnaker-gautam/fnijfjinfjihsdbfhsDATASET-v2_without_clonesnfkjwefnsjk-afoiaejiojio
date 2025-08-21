//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
typedef struct {
    int sock;    // Socket descriptor
    char name[50]; // Client name
} client_t;

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }
    return client_sock;
}

// Function to send and receive data to/from a client
int send_receive(int sock, char *message) {
    int bytes_sent = send(sock, message, strlen(message), 0);
    if (bytes_sent < 0) {
        perror("send failed");
        exit(1);
    }
    char buffer[1024];
    int bytes_received = recv(sock, buffer, 1024, 0);
    if (bytes_received < 0) {
        perror("recv failed");
        exit(1);
    }
    printf("Received message: %s\n", buffer);
    return bytes_received;
}

// Main function
int main(int argc, char *argv[]) {
    // Create a server socket
    int server_sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        exit(1);
    }

    // Bind the server socket to a port
    int port = PORT;
    if (bind_socket(server_sock, port) < 0) {
        exit(1);
    }

    // Listen for incoming connections
    if (listen_socket(server_sock) < 0) {
        exit(1);
    }

    printf("Server listening on port %d...\n", port);

    // Accept an incoming connection
    int client_sock = accept_connection(server_sock);
    if (client_sock < 0) {
        exit(1);
    }

    // Send and receive data to/from the client
    char message[] = "Hello, client!";
    int bytes_sent = send_receive(client_sock, message);
    if (bytes_sent < 0) {
        exit(1);
    }

    // Close the client socket
    close(client_sock);

    return 0;
}