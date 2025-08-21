//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

// Structure to hold client and server information
typedef struct {
    char name[MAX_CLIENT_LENGTH];
    char message[MAX_CLIENT_LENGTH];
} client_info_t;

// Function to create a socket
int create_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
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
        perror("binding failed");
        exit(1);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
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

// Function to send and receive data between sockets
int send_receive(int sock, char *message) {
    int sent = send(sock, message, strlen(message), 0);
    if (sent < 0) {
        perror("sending failed");
        exit(1);
    }
    char buffer[1024];
    int received = recv(sock, buffer, 1024, 0);
    if (received < 0) {
        perror("receiving failed");
        exit(1);
    }
    printf("Received message: %s\n", buffer);
    return received;
}

int main(void) {
    int sock = create_socket();
    if (sock < 0) {
        exit(1);
    }

    // Bind the socket to a port
    int port = 8080;
    sock = bind_socket(sock, port);
    if (sock < 0) {
        exit(1);
    }

    // Listen for incoming connections
    sock = listen_socket(sock);
    if (sock < 0) {
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        int client_sock = accept_connection(sock);
        if (client_sock < 0) {
            exit(1);
        }

        // Send and receive data between sockets
        char message[] = "Hello, client!";
        int sent = send_receive(client_sock, message);
        if (sent < 0) {
            exit(1);
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}