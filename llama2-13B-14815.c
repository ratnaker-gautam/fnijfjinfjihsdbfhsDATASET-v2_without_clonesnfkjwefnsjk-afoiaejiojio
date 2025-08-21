//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Structure to hold the server and client information
typedef struct {
    int sock;   // Socket descriptor
    char name[50]; // Name of the client
} client_info_t;

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind the socket to a port
int bind_socket(int sock, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(1);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 5) < 0) {
        perror("listening failed");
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

// Function to send and receive messages between the server and client
int send_message(int sock, char *message) {
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("sending failed");
        exit(1);
    }
    return sock;
}

int receive_message(int sock, char *message, int max_len) {
    if (recv(sock, message, max_len, 0) < 0) {
        perror("receiving failed");
        exit(1);
    }
    return sock;
}

// Main function to start the server and client
int main() {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        exit(1);
    }

    // Bind the socket to a port
    int port = 8888;
    bind_socket(sock, port);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int client_sock = accept_connection(sock);

    // Send and receive messages between the server and client
    char message[] = "Welcome, brave knight!";
    send_message(client_sock, message);

    char client_message[100];
    receive_message(client_sock, client_message, 100);
    printf("Client says: %s\n", client_message);

    // Close the socket
    close(client_sock);

    return 0;
}