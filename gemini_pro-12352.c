//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number to listen on
#define PORT 5000

// Create a TCP socket
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Bind the socket to the port
void bind_socket(int sockfd) {
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections
void listen_socket(int sockfd) {
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
    int connfd;
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    if ((connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return connfd;
}

// Send data to the connected client
void send_data(int connfd, char *data) {
    if (send(connfd, data, strlen(data), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }
}

// Receive data from the connected client
char *receive_data(int connfd) {
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (recv(connfd, buffer, 1024, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    return strdup(buffer);
}

// Close the socket
void close_socket(int sockfd) {
    close(sockfd);
}

int main() {
    // Create a socket
    int sockfd = create_socket();

    // Bind the socket to the port
    bind_socket(sockfd);

    // Listen for incoming connections
    listen_socket(sockfd);

    while (1) {
        // Accept an incoming connection
        int connfd = accept_connection(sockfd);

        // Receive data from the connected client
        char *data = receive_data(connfd);

        // Send data to the connected client
        send_data(connfd, "Hello from the server!\n");

        // Close the connection
        close_socket(connfd);
    }

    // Close the socket
    close_socket(sockfd);

    return 0;
}