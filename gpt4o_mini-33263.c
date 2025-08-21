//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define START_PORT 1
#define END_PORT 1024

void checkPort(const char *ip, int port) {
    int sock;
    struct sockaddr_in server;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return;
    }

    // Set timeout for the connection
    struct timeval timeout;
    timeout.tv_sec = 1; // 1 second timeout
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof timeout);

    // Initialize the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);

    // Try to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        // Port is closed
        printf("Port %d is closed\n", port);
    } else {
        // Port is open
        printf("Port %d is open\n", port);
    }

    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];

    // Begin the scanning process
    printf("Starting scan on IP: %s\n", ip);
    printf("Scanning ports from %d to %d...\n", START_PORT, END_PORT);

    for (int port = START_PORT; port <= END_PORT; port++) {
        checkPort(ip, port);
    }

    printf("Scan completed.\n");
    return 0;
}