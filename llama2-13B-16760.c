//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to store client information
typedef struct {
    int sock;
    char *name;
} client_t;

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("Socket creation failed");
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
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_socket(int sock) {
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int client_sock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);
    if (client_sock < 0) {
        perror("Accepting failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive data between client and server
int send_recv(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buff[1024];
    recv(sock, buff, 1024, 0);
    printf("%s\n", buff);
    return 0;
}

int main(int argc, char *argv[]) {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a port
    sock = bind_socket(sock, PORT);
    if (sock < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    sock = listen_socket(sock);
    if (sock < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    int client_sock = accept_socket(sock);
    if (client_sock < 0) {
        perror("Accepting failed");
        exit(EXIT_FAILURE);
    }

    // Send and receive data between client and server
    char message[] = "Hello, client!";
    send_recv(client_sock, message);

    // Close the socket
    close(client_sock);
    return 0;
}