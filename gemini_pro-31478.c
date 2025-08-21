//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Configuration structure
typedef struct {
    int port;
    char *bind_address;
    int backlog;
    int buffer_size;
} proxy_config_t;

// Default configuration values
#define DEFAULT_PORT 8080
#define DEFAULT_BIND_ADDRESS "0.0.0.0"
#define DEFAULT_BACKLOG 10
#define DEFAULT_BUFFER_SIZE 1024

// Function to parse command line arguments
void parse_args(int argc, char **argv, proxy_config_t *config) {
    int opt;

    while ((opt = getopt(argc, argv, "p:a:b:s:")) != -1) {
        switch (opt) {
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'a':
                config->bind_address = optarg;
                break;
            case 'b':
                config->backlog = atoi(optarg);
                break;
            case 's':
                config->buffer_size = atoi(optarg);
                break;
        }
    }
}

// Function to create a socket
int create_socket(proxy_config_t *config) {
    int sockfd;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return -1;
    }

    // Bind the socket to the specified address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(config->bind_address);
    addr.sin_port = htons(config->port);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, config->backlog) == -1) {
        perror("listen");
        return -1;
    }

    return sockfd;
}

// Function to handle client connections
void handle_client(int client_sockfd, proxy_config_t *config) {
    char buffer[config->buffer_size];
    int nbytes;

    // Receive the request from the client
    nbytes = recv(client_sockfd, buffer, config->buffer_size, 0);
    if (nbytes == -1) {
        perror("recv");
        close(client_sockfd);
        return;
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *url = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (method == NULL || url == NULL || version == NULL) {
        // Send an error response to the client
        char error[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
        send(client_sockfd, error, strlen(error), 0);
        close(client_sockfd);
        return;
    }

    // Connect to the destination server
    int server_sockfd;
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(url);
    server_addr.sin_port = htons(80);
    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        close(client_sockfd);
        return;
    }
    if (connect(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(client_sockfd);
        close(server_sockfd);
        return;
    }

    // Send the request to the destination server
    send(server_sockfd, buffer, nbytes, 0);

    // Receive the response from the destination server
    while ((nbytes = recv(server_sockfd, buffer, config->buffer_size, 0)) > 0) {
        // Send the response to the client
        send(client_sockfd, buffer, nbytes, 0);
    }

    // Close the client and server sockets
    close(client_sockfd);
    close(server_sockfd);
}

int main(int argc, char **argv) {
    proxy_config_t config;

    // Parse the command line arguments
    parse_args(argc, argv, &config);

    // Create the socket
    int sockfd = create_socket(&config);
    if (sockfd == -1) {
        return EXIT_FAILURE;
    }

    // Main loop
    while (1) {
        // Accept a client connection
        int client_sockfd;
        struct sockaddr_in client_addr;
        socklen_t client_addrlen = sizeof(client_addr);
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addrlen);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the client connection
        handle_client(client_sockfd, &config);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}