//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080

// Structure to hold client and server information
struct client_info {
    int sock; // Socket for communication
    char name[50]; // Name of the client
    char message[100]; // Message from the client
};

// Function to create a socket
int create_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind the socket to a specific address and port
void bind_socket(int sock, struct sockaddr_in *server_addr) {
    bzero(server_addr, sizeof(struct sockaddr_in));
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr->sin_addr);
    if (bind(sock, (struct sockaddr *)server_addr, sizeof(struct sockaddr_in)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
}

// Function to accept an incoming connection and create a new socket
int accept_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive messages between the client and server
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buffer[100];
    recv(sock, buffer, 100, 0);
    printf("%s\n", buffer);
}

// Function to handle client connections
void handle_client(int sock) {
    char name[50];
    char message[100];
    printf("Client connected! Name: ");
    fgets(name, 50, stdin);
    printf("Message: ");
    fgets(message, 100, stdin);
    send_receive(sock, message);
    printf("Server: %s\n", name);
}

// Function to start the server
int main(void) {
    int sock = create_socket();
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(struct sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    bind_socket(sock, &server_addr);
    listen_socket(sock);

    while (1) {
        int client_sock = accept_connection(sock);
        handle_client(client_sock);
        close(client_sock);
    }

    return 0;
}