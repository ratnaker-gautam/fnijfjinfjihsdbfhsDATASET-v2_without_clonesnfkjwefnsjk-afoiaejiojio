//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

// Define the port range to scan
#define START_PORT 1
#define END_PORT 65535

// Function to scan a single port
int scan_port(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Set the socket address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid IP address: %s\n", ip);
        close(sockfd);
        return -1;
    }

    // Connect to the port
    if (connect(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        close(sockfd);
        return 0;
    }

    // Close the socket
    close(sockfd);

    // Port is open
    return 1;
}

// Function to scan a range of ports
void scan_ports(const char *ip, int start_port, int end_port) {
    int port;

    // Iterate over the port range
    for (port = start_port; port <= end_port; port++) {
        // Scan the port
        if (scan_port(ip, port)) {
            printf("Port %d is open\n", port);
        }
    }
}

int main(int argc, char **argv) {
    // Check for arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the IP address
    const char *ip = argv[1];

    // Scan the port range
    scan_ports(ip, START_PORT, END_PORT);

    return EXIT_SUCCESS;
}