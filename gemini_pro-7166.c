//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port range to scan
#define START_PORT 1
#define END_PORT 65535

// Define the timeout for each port scan
#define TIMEOUT 1

// Create a socket and connect to the specified IP address and port
int connect_to_port(const char *ip_address, int port) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    // Connect to the specified IP address and port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip_address);
    serv_addr.sin_port = htons(port);
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        close(sockfd);
        return -1;
    }

    return sockfd;
}

// Scan the specified IP address for open ports
void port_scan(const char *ip_address) {
    // Iterate through the specified port range
    for (int port = START_PORT; port <= END_PORT; port++) {
        // Connect to the specified port
        int sockfd = connect_to_port(ip_address, port);

        // Check if the port is open
        if (sockfd >= 0) {
            printf("Port %d is open\n", port);
            close(sockfd);
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the IP address was specified
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Scan the specified IP address for open ports
    port_scan(argv[1]);

    return EXIT_SUCCESS;
}