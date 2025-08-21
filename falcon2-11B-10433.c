//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the server port
#define PORT 8080

// Function to create a TCP socket
int createSocket(int domain, int type, int protocol) {
    int sockfd;
    if ((sockfd = socket(domain, type, protocol)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind the socket to the given IP address and port
int bindSocket(int sockfd, const char* ip, int port) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &server_address.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }
    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to listen for incoming connections
int listenSocket(int sockfd, int backlog) {
    if (listen(sockfd, backlog) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to accept a new connection
int acceptConnection(int sockfd) {
    struct sockaddr_in client_address;
    int client_sockfd;
    socklen_t client_len = sizeof(client_address);
    if ((client_sockfd = accept(sockfd, (struct sockaddr*)&client_address, &client_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sockfd;
}

// Function to handle incoming messages
void handleMessage(int client_sockfd) {
    char buffer[1024];
    int bytes_read = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message: %s\n", buffer);
}

// Function to close a socket
void closeSocket(int sockfd) {
    if (close(sockfd) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Create the socket
    int server_sockfd = createSocket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the address
    server_sockfd = bindSocket(server_sockfd, "127.0.0.1", PORT);
    if (server_sockfd < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket to listen mode
    server_sockfd = listenSocket(server_sockfd, 5);
    if (server_sockfd < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a new connection
        int client_sockfd = acceptConnection(server_sockfd);
        if (client_sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle the incoming message
        handleMessage(client_sockfd);

        // Close the client socket
        closeSocket(client_sockfd);
    }

    return 0;
}