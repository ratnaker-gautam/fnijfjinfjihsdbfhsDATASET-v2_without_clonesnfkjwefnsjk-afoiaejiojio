//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 100

// Define the timeout value for the socket connection
#define TIMEOUT_SECS 2

int main(int argc, char *argv[]) {
    // Check if the user has provided a valid IP address
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // Get the IP address from the user
    char *ip_address = argv[1];

    // Create a socket for the scan
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set the socket timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT_SECS;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Create the sockaddr_in structure for the target IP address
    struct sockaddr_in target_addr;
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(0);
    target_addr.sin_addr.s_addr = inet_addr(ip_address);

    // Scan the ports from 1 to MAX_PORTS
    for (int port = 1; port <= MAX_PORTS; port++) {
        // Set the port number in the sockaddr_in structure
        target_addr.sin_port = htons(port);

        // Connect to the target IP address and port
        if (connect(sockfd, (struct sockaddr *) &target_addr, sizeof(target_addr)) == 0) {
            // The port is open
            printf("Port %d is open\n", port);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}