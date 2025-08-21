//Falcon-180B DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"

// Function to handle errors and print messages
void error(const char *msg) {
    perror(msg);
    exit(1);
}

// Function to send data over the network
int send_data(int sock, const char *buffer) {
    int sent = send(sock, buffer, strlen(buffer), 0);
    if (sent == -1) {
        error("Send failed");
    }
    return sent;
}

// Function to receive data over the network
int receive_data(int sock, char *buffer, int size) {
    int received = recv(sock, buffer, size, 0);
    if (received == -1) {
        error("Receive failed");
    }
    return received;
}

// Function to handle a single client connection
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = receive_data(client_socket, buffer, BUFFER_SIZE);
        if (bytes_received <= 0) {
            break;
        }
        printf("Received message: %s\n", buffer);
        send_data(client_socket, "ACK");
    }
    close(client_socket);
}

// Function to start the server and listen for connections
void start_server() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error("Socket failed");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("Bind failed");
    }

    if (listen(server_socket, 5) == -1) {
        error("Listen failed");
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket == -1) {
            error("Accept failed");
        }
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        handle_client(client_socket);
    }
}

int main() {
    start_server();
    return 0;
}