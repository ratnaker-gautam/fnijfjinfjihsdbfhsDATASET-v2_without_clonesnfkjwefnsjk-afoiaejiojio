//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Function to print the contents of the packet
void print_packet(char* packet) {
    printf("%s", packet);
}

// Function to receive the packet data
int receive_packet(int sockfd, char* buffer, int buffer_size) {
    int n = 0;
    while (n < buffer_size) {
        n += read(sockfd, &buffer[n], buffer_size - n);
        if (n < buffer_size)
            break;
    }
    return n;
}

// Function to send the packet data
int send_packet(int sockfd, char* buffer, int buffer_size) {
    int n = 0;
    while (n < buffer_size) {
        n += write(sockfd, &buffer[n], buffer_size - n);
        if (n < buffer_size)
            break;
    }
    return n;
}

// Function to create a socket and bind it to a port
int create_socket(int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(1);
    }
    return sockfd;
}

// Function to listen for incoming connections
int listen(int sockfd, int backlog) {
    if (listen(sockfd, backlog) < 0) {
        perror("Error listening for connections");
        exit(1);
    }
    return sockfd;
}

// Function to accept incoming connections
int accept_connection(int sockfd) {
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    int new_sockfd = accept(sockfd, (struct sockaddr*)&client, &client_len);
    if (new_sockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }
    return new_sockfd;
}

// Function to receive data from the client
int recv_from_client(int sockfd, char* buffer, int buffer_size) {
    int n = 0;
    while (n < buffer_size) {
        n += read(sockfd, &buffer[n], buffer_size - n);
        if (n < buffer_size)
            break;
    }
    return n;
}

// Function to send data to the client
int send_to_client(int sockfd, char* buffer, int buffer_size) {
    int n = 0;
    while (n < buffer_size) {
        n += write(sockfd, &buffer[n], buffer_size - n);
        if (n < buffer_size)
            break;
    }
    return n;
}

// Function to close the socket
void close_socket(int sockfd) {
    if (close(sockfd) < 0) {
        perror("Error closing socket");
    }
}

int main() {
    int port = 8080;
    int sockfd = create_socket(port);
    listen(sockfd, 5);
    while (1) {
        int new_sockfd = accept_connection(sockfd);
        char buffer[1024];
        int buffer_size = sizeof(buffer);
        recv_from_client(new_sockfd, buffer, buffer_size);
        print_packet(buffer);
        send_to_client(new_sockfd, buffer, buffer_size);
        close_socket(new_sockfd);
    }
    close_socket(sockfd);
    return 0;
}