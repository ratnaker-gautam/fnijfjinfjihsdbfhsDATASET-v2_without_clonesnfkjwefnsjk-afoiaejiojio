//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

// Function to establish connection
int establish_connection(const char* server_ip, const int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set address information for server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/port");
        return -1;
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return -1;
    }

    return sockfd;
}

// Function to send data
int send_data(int sockfd, const char* data, const int len) {
    return send(sockfd, data, len, 0);
}

// Function to receive data
int recv_data(int sockfd, char* buf, const int len) {
    return recv(sockfd, buf, len, 0);
}

// Main program
int main() {
    const char* server_ip = "127.0.0.1";
    const int port = 8080;

    // Establish connection
    int sockfd = establish_connection(server_ip, port);
    if (sockfd < 0) {
        perror("Error establishing connection");
        return 1;
    }

    // Send data
    const char* message = "Hello, world!";
    int len = strlen(message);
    if (send_data(sockfd, message, len) < 0) {
        perror("Error sending data");
        return 1;
    }

    // Receive data
    char buf[1024];
    int recv_len;
    while ((recv_len = recv_data(sockfd, buf, sizeof(buf))) > 0) {
        printf("%s\n", buf);
    }
    if (recv_len < 0) {
        perror("Error receiving data");
        return 1;
    }

    // Close connection
    close(sockfd);

    return 0;
}