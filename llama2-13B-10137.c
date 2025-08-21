//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the server and client information
struct servant {
    int sock;
    char name[50];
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

// Function to bind the socket to a specific address and port
void bind_socket(int sock, char *host, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(host);
    server_addr.sin_port = htons(port);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }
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

// Function to send and receive data between the server and client
void send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buffer[256];
    recv(sock, buffer, 256, 0);
    printf("Received message: %s\n", buffer);
}

// Function to start the server
void start_server(void) {
    int sock = create_socket();
    bind_socket(sock, "127.0.0.1", PORT);
    listen_socket(sock);
    int client_sock = accept_connection(sock);
    char message[] = "Welcome to the medieval kingdom!";
    send_receive(client_sock, message);
    close(client_sock);
}

// Function to start the client
void start_client(char *host) {
    int sock = create_socket();
    bind_socket(sock, host, PORT);
    listen_socket(sock);
    int server_sock = accept_connection(sock);
    char message[] = "Greetings from the client!";
    send_receive(server_sock, message);
    close(server_sock);
}

int main(void) {
    start_server();
    start_client("127.0.0.1");
    return 0;
}