//Falcon2-11B DATASET v1.0 Category: Networking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>

// Function to send data to client
void send_data(int client_socket, char *data)
{
    int bytes_sent = send(client_socket, data, strlen(data), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }
}

// Function to receive data from client
char* receive_data(int client_socket)
{
    char buffer[1024];
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }
    return buffer;
}

// Function to create a socket
int create_socket(int port)
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }
    return sockfd;
}

// Function to bind the socket to an address and port
int bind_socket(int sockfd, struct sockaddr_in *server_addr, int port)
{
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr->sin_family = AF_INET;
    server_addr->sin_addr.s_addr = INADDR_ANY;
    server_addr->sin_port = htons(port);

    int bind_result = bind(sockfd, (struct sockaddr *)server_addr, sizeof(*server_addr));
    if (bind_result < 0) {
        perror("bind");
        exit(1);
    }
    return 0;
}

// Function to listen for incoming connections
int listen_for_connections(int sockfd, int backlog)
{
    int listen_result = listen(sockfd, backlog);
    if (listen_result < 0) {
        perror("listen");
        exit(1);
    }
    return 0;
}

// Function to accept incoming connections
int accept_connections(int sockfd)
{
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_socket = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        perror("accept");
        exit(1);
    }
    return client_socket;
}

// Function to handle incoming connections
void handle_client_connection(int client_socket, int backlog)
{
    char buffer[1024];
    char *response;

    // Send a welcome message to the client
    send_data(client_socket, "Welcome to the server!\n");

    // Receive data from the client
    response = receive_data(client_socket);

    // Close the client connection
    close(client_socket);
}

int main()
{
    int server_fd, client_fd, port_no;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[1024];

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Create a socket
    server_fd = create_socket(8080);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address and port
    bind_socket(server_fd, &server_addr, 8080);
    if (bind_socket(server_fd, &server_addr, 8080) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    listen_for_connections(server_fd, 5);
    if (listen_for_connections(server_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    client_fd = accept_connections(server_fd);
    if (client_fd < 0) {
        perror("accept");
        exit(1);
    }

    // Handle the client connection
    handle_client_connection(client_fd, 5);

    // Clean up
    close(server_fd);
    close(client_fd);
    return 0;
}