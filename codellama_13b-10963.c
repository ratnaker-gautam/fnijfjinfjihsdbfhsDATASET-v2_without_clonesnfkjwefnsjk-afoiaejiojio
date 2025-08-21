//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: visionary
// Visionary C Port Scanner Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Define the port range to scan
#define PORT_START 1
#define PORT_END 1024

// Define the IP address to scan
#define IP_ADDRESS "192.168.1.1"

// Define the timeout for each connection
#define TIMEOUT 1000

int main() {
    // Initialize the socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the socket timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT / 1000;
    timeout.tv_usec = (TIMEOUT % 1000) * 1000;
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("Error setting socket timeout");
        exit(1);
    }

    // Set the IP address and port range
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT_START);
    addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    // Scan the port range
    for (int port = PORT_START; port <= PORT_END; port++) {
        addr.sin_port = htons(port);
        if (connect(sock, (struct sockaddr*) &addr, sizeof(addr)) == 0) {
            printf("Port %d is open\n", port);
        }
        close(sock);
    }

    return 0;
}