//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

// Function to print the IP address and port number of a given socket
void print_socket_info(int sockfd) {
    struct sockaddr_in addr;
    int addr_len = sizeof(addr);
    getsockname(sockfd, (struct sockaddr*)&addr, &addr_len);
    printf("IP Address: %s\n", inet_ntoa(addr.sin_addr));
    printf("Port Number: %d\n", ntohs(addr.sin_port));
}

// Function to monitor incoming packets on a given socket
void monitor_packets(int sockfd) {
    char buffer[4096];
    int bytes_read = read(sockfd, buffer, sizeof(buffer));
    while (bytes_read > 0) {
        printf("Received packet: %s\n", buffer);
        bytes_read = read(sockfd, buffer, sizeof(buffer));
    }
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up socket options
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval));

    // Set up server socket address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server socket to a port
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    int client_sockfd = accept(sockfd, NULL, NULL);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Print socket information
    printf("Accepted connection on client socket: %d\n", client_sockfd);
    print_socket_info(client_sockfd);

    // Monitor incoming packets
    monitor_packets(client_sockfd);

    // Close socket
    close(client_sockfd);
    close(sockfd);

    return 0;
}