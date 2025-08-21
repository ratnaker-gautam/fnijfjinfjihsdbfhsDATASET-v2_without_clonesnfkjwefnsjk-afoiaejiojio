//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

typedef struct sockaddr_in sockaddr_in;
typedef struct sockaddr sockaddr;

// Server function
void server(int port) {
    int server_socket, client_socket;
    sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[1024];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create server socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Unable to bind server socket");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        perror("Unable to listen on server socket");
        exit(1);
    }

    while (true) {
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (sockaddr*) &client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Unable to accept client connection");
            continue;
        }

        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received < 0) {
            perror("Unable to receive data from client");
            close(client_socket);
            continue;
        }

        printf("Received data from client: %s\n", buffer);

        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Hello from server!");
        int bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            perror("Unable to send data to client");
            close(client_socket);
            continue;
        }

        close(client_socket);
    }

    close(server_socket);
}

// Client function
void client(char* ip_address, int port) {
    int client_socket;
    sockaddr_in server_addr;
    char buffer[1024];

    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("Unable to create client socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip_address);
    server_addr.sin_port = htons(port);

    if (connect(client_socket, (sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Unable to connect to server");
        exit(1);
    }

    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "Hello from client!");
    int bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("Unable to send data to server");
        close(client_socket);
        exit(1);
    }

    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("Unable to receive data from server");
        close(client_socket);
        exit(1);
    }

    printf("Received data from server: %s\n", buffer);

    close(client_socket);
}

int main() {
    // Start server on port 8080
    int server_port = 8080;
    server(server_port);

    // Connect to server on IP address 127.0.0.1 and port 8080
    char* ip_address = "127.0.0.1";
    client(ip_address, server_port);

    return 0;
}