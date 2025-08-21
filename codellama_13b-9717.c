//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
/*
 * C Port Scanner Example Program
 *
 * This program scans a given IP address and ports, and
 * reports whether the port is open or closed.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 100 // Number of ports to scan
#define BUFFER_SIZE 1024 // Size of receive buffer

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    int sockfd;
    struct sockaddr_in servaddr;
    char recv_buf[BUFFER_SIZE];
    int port;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Could not create socket\n");
        return 1;
    }

    // Initialize server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(ip_address);
    servaddr.sin_port = htons(PORT_RANGE);

    // Scan ports
    for (port = 0; port < PORT_RANGE; port++) {
        servaddr.sin_port = htons(port);

        // Connect to server
        if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
            printf("Error: Could not connect to server\n");
            continue;
        }

        // Receive data
        recv(sockfd, recv_buf, BUFFER_SIZE, 0);

        // Check if data received
        if (strcmp(recv_buf, "Connection established") != 0) {
            printf("Port %d is closed\n", port);
        } else {
            printf("Port %d is open\n", port);
        }

        // Close connection
        close(sockfd);
    }

    // Close socket
    close(sockfd);

    return 0;
}