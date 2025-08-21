//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port range to scan
#define PORT_MIN 1
#define PORT_MAX 65535

// Create a socket and connect to the specified IP and port
int connect_to_port(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0) {
        perror("Error converting IP address");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        return -1;
    }

    return sockfd;
}

// Scan the specified IP address for open ports
void scan_ports(const char *ip) {
    int port;

    // Iterate over the port range
    for (port = PORT_MIN; port <= PORT_MAX; port++) {
        // Connect to the port
        int sockfd = connect_to_port(ip, port);

        // Check if the port is open
        if (sockfd >= 0) {
            printf("Port %d is open\n", port);
            close(sockfd);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Scan the specified IP address for open ports
    scan_ports(argv[1]);

    return EXIT_SUCCESS;
}