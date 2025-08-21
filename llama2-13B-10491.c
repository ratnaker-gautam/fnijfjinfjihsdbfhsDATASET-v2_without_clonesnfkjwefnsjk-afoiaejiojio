//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the client and server information
typedef struct {
    int sock;
    char *host;
    int port;
} client_server_info_t;

// Function to create a new client socket
void create_client_socket(client_server_info_t *info) {
    info->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (info->sock == -1) {
        perror("socket creation failed");
        exit(1);
    }
}

// Function to create a new server socket
void create_server_socket(client_server_info_t *info) {
    info->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (info->sock == -1) {
        perror("socket creation failed");
        exit(1);
    }
}

// Function to bind the server socket to a specific address and port
void bind_server_socket(client_server_info_t *info) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (bind(info->sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(1);
    }
}

// Function to listen for incoming connections on the server socket
void listen_server_socket(client_server_info_t *info) {
    if (listen(info->sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }
}

// Function to accept an incoming connection on the server socket
void accept_connection(client_server_info_t *info) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(info->sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock == -1) {
        perror("accept failed");
        exit(1);
    }
    printf("Connection accepted from client %s\n", inet_ntoa(client_addr.sin_addr));
}

// Function to send and receive data between the client and server
void send_receive(client_server_info_t *info) {
    char buffer[1024];
    printf("Client: %s\n", info->host);
    send(info->sock, buffer, strlen(buffer), 0);
    recv(info->sock, buffer, 1024, 0);
    printf("Server: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    // Create a new client socket
    client_server_info_t client_info;
    create_client_socket(&client_info);

    // Create a new server socket
    client_server_info_t server_info;
    create_server_socket(&server_info);

    // Bind the server socket to a specific address and port
    bind_server_socket(&server_info);

    // Listen for incoming connections on the server socket
    listen_server_socket(&server_info);

    // Accept an incoming connection on the server socket
    accept_connection(&server_info);

    // Send and receive data between the client and server
    send_receive(&client_info);

    // Close the sockets
    close(client_info.sock);
    close(server_info.sock);

    return 0;
}