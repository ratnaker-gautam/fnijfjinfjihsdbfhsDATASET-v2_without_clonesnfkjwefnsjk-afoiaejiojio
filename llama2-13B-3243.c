//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket to a specific address and port
int bind_socket(int sock, struct sockaddr_in *serv_addr, socklen_t addrlen) {
    if (bind(sock, serv_addr, addrlen) < 0) {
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
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive data to/from a client
int send_recv(int sock, char *message, int message_len) {
    if (send(sock, message, message_len, 0) < 0) {
        perror("sending failed");
        exit(EXIT_FAILURE);
    }
    char buff[1024];
    recv(sock, buff, 1024, 0);
    printf("Received message: %s\n", buff);
    return 0;
}

int main() {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };
    socklen_t addrlen = sizeof(serv_addr);

    // Bind the socket to the specific address and port
    bind_socket(sock, (struct sockaddr *)&serv_addr, addrlen);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int client_sock = accept_connection(sock);

    // Send and receive data to/from the client
    char message[] = "Hello, client!";
    send_recv(client_sock, message, strlen(message));

    // Close the socket
    close(client_sock);

    return 0;
}