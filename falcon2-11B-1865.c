//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Function to handle incoming connections
void handle_connection(int sockfd, char *ip_address, int port) {
    // Receive data from client
    char buffer[1024];
    int n = recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Received data from %s:%d: %s\n", ip_address, port, buffer);

    // Close connection
    close(sockfd);
}

// Function to create a TCP socket
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in server_address;
    int opt = 1;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));

    // Initialize server address structure
    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(port);

    // Bind socket to port
    if (bind(sockfd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Main function
int main() {
    int server_sockfd, port, num_clients;
    struct sockaddr_in client_address;
    int opt = 1;
    char buffer[1024];
    char *ip_address = NULL;

    // Create server socket
    server_sockfd = create_socket(8000);
    if (server_sockfd < 0) {
        perror("create_socket");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        // Accept connection
        client_address.sin_family = AF_INET;
        port = htons(0);
        bzero((char *) &client_address, sizeof(client_address));
        if ((num_clients = accept(server_sockfd, (struct sockaddr *) &client_address, (socklen_t *) &port)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Handle connection
        handle_connection(num_clients, ip_address, port);
    }

    return 0;
}