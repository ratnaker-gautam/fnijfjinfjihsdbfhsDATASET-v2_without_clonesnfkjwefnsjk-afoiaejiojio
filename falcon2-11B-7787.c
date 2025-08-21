//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Define constants
#define PORT 1234

// Function to create a socket
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind the socket to a specific port
void bind_socket(int sockfd, const char* hostname, const int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_for_connections(int sockfd, const int backlog) {
    if (listen(sockfd, backlog) < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }
}

// Function to accept incoming connections
int accept_connections(int sockfd) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    int client_sockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    return client_sockfd;
}

// Function to receive data from the client
void receive_data(int sockfd, char* buffer, const int buffer_size) {
    int bytes_received = recv(sockfd, buffer, buffer_size, 0);
    if (bytes_received < 0) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }
}

// Function to send data to the client
void send_data(int sockfd, const char* message, const int message_length) {
    if (send(sockfd, message, message_length, 0) < 0) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }
}

// Function to close the socket
void close_socket(int sockfd) {
    close(sockfd);
}

int main() {
    int server_sockfd = create_socket();
    bind_socket(server_sockfd, "localhost", PORT);
    listen_for_connections(server_sockfd, 5);

    while (1) {
        int client_sockfd = accept_connections(server_sockfd);
        char buffer[1024];
        receive_data(client_sockfd, buffer, sizeof(buffer));
        printf("Received message: %s\n", buffer);

        send_data(client_sockfd, "Thank you for connecting!", strlen("Thank you for connecting!"));
        close_socket(client_sockfd);
    }

    close_socket(server_sockfd);
    return 0;
}