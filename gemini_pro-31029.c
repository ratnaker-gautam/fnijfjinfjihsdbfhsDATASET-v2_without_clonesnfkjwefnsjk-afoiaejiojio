//GEMINI-pro DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Default configuration values
#define DEFAULT_PORT 80
#define DEFAULT_HOST "google.com"
#define DEFAULT_BUFFER_SIZE 1024

// Structure to hold configuration options
typedef struct {
    char *host;
    int port;
    int buffer_size;
} config_t;

// Function to parse command line arguments and update configuration options
void parse_args(int argc, char **argv, config_t *config) {
    int opt;
    while ((opt = getopt(argc, argv, "h:p:b:")) != -1) {
        switch (opt) {
            case 'h':
                config->host = optarg;
                break;
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'b':
                config->buffer_size = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s [-h host] [-p port] [-b buffer_size]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }
}

// Function to create a socket and connect to the specified host and port
int create_socket(config_t *config) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(config->port);
    server_addr.sin_addr.s_addr = inet_addr(config->host);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to send a request to the server
void send_request(int sockfd, config_t *config) {
    char request[DEFAULT_BUFFER_SIZE];

    // Construct the request
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", config->host);

    // Send the request
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }
}

// Function to receive a response from the server
void receive_response(int sockfd, config_t *config) {
    char response[config->buffer_size];
    int nbytes;

    // Receive the response
    while ((nbytes = recv(sockfd, response, config->buffer_size, 0)) > 0) {
        // Write the response to stdout
        fwrite(response, 1, nbytes, stdout);
    }

    if (nbytes == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main(int argc, char **argv) {
    config_t config;

    // Parse command line arguments
    parse_args(argc, argv, &config);

    // Create a socket and connect to the server
    int sockfd = create_socket(&config);

    // Send a request to the server
    send_request(sockfd, &config);

    // Receive a response from the server
    receive_response(sockfd, &config);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}