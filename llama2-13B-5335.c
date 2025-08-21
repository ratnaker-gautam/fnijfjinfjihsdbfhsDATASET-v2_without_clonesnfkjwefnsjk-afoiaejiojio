//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock;
    sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind a socket
int bind_socket(int sock, struct sockaddr *address) {
    if (bind(sock, address, sizeof(struct sockaddr)) < 0) {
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
int accept_socket(int sock) {
    struct sockaddr client_address;
    socklen_t client_address_len = sizeof(struct sockaddr);
    int client_sock = accept(sock, &client_address, &client_address_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }
    return client_sock;
}

// Function to send data over a socket
int send_data(int sock, char *data, int len) {
    if (send(sock, data, len, 0) < len) {
        perror("sending failed");
        exit(1);
    }
    return sock;
}

// Function to receive data over a socket
int recv_data(int sock, char *data, int len) {
    if (recv(sock, data, len, 0) < len) {
        perror("receiving failed");
        exit(1);
    }
    return sock;
}

int main() {
    int sock = create_socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind_socket(sock, (struct sockaddr *)&server_address) < 0) {
        perror("binding failed");
        exit(1);
    }

    if (listen_socket(sock) < 0) {
        perror("listening failed");
        exit(1);
    }

    struct sockaddr client_address;
    socklen_t client_address_len = sizeof(struct sockaddr);
    int client_sock = accept_socket(sock);

    char buffer[BUFFER_SIZE];
    int bytes_received = recv_data(client_sock, buffer, BUFFER_SIZE);
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    int bytes_sent = send_data(client_sock, message, strlen(message));
    if (bytes_sent < 0) {
        perror("sending failed");
        exit(1);
    }

    // Close the socket
    close(client_sock);

    return 0;
}