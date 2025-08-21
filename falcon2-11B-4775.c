//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: futuristic
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/tcp.h>
#include <netdb.h>

// Function to create a socket
int create_socket() {
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind the socket to a specific IP address and port
int bind_socket(int sockfd, char* host, int port) {
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &serv_addr.sin_addr);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to start listening on the socket
int listen_socket(int sockfd) {
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to accept connections from clients
int accept_connection(int sockfd) {
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    client_addr_len = sizeof(client_addr);
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return client_sockfd;
}

// Function to handle client connections
void handle_client(int client_sockfd) {
    char buffer[1024];
    int n;
    while ((n = read(client_sockfd, buffer, sizeof(buffer))) > 0) {
        printf("Received data from client: %s\n", buffer);
        send(client_sockfd, buffer, n, 0);
    }
    close(client_sockfd);
}

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in serv_addr, client_addr;
    int opt = 1;
    char buffer[1024];
    server_sockfd = create_socket();
    if (server_sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    bind_socket(server_sockfd, "127.0.0.1", 8080);
    listen_socket(server_sockfd);
    client_sockfd = accept_connection(server_sockfd);
    if (client_sockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    handle_client(client_sockfd);
    close(server_sockfd);
    close(client_sockfd);
    return 0;
}