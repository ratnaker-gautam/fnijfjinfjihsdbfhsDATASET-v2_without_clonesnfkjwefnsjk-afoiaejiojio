//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>

// Function to create a socket
int create_socket() {
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket creation");
        exit(1);
    }
    return sockfd;
}

// Function to connect to the server
int connect_to_server(int sockfd, struct sockaddr_in server_addr) {
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error in connection");
        exit(1);
    }
    return sockfd;
}

// Function to send data to the server
ssize_t send_data(int sockfd, const char* data, size_t len) {
    return send(sockfd, data, len, 0);
}

// Function to receive data from the server
ssize_t receive_data(int sockfd, char* data, size_t len) {
    return recv(sockfd, data, len, 0);
}

// Function to close the socket
void close_socket(int sockfd) {
    if (close(sockfd) < 0) {
        perror("Error in closing socket");
    }
}

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;

    // Get the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Error in converting IP address");
        exit(1);
    }

    // Create the socket
    sockfd = create_socket();
    if (sockfd < 0) {
        perror("Error in socket creation");
        exit(1);
    }

    // Connect to the server
    connect_to_server(sockfd, server_addr);

    // Send the HTTP request
    const char* request = "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n";
    send_data(sockfd, request, strlen(request));

    // Receive the response
    char response[4096];
    n = receive_data(sockfd, response, sizeof(response));
    printf("Received %zd bytes from server:\n", n);
    printf("%s", response);

    // Close the socket
    close_socket(sockfd);

    return 0;
}