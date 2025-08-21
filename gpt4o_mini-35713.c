//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define TIMEOUT 1

void display_instructions() {
    printf("Port Scanner - A tool to scan for open TCP ports.\n");
    printf("Usage: ./portscanner <IP_ADDRESS>\n");
    printf("Example: ./portscanner 192.168.1.1\n");
}

void scan_port(const char *ip_address, int port) {
    int sock;
    struct sockaddr_in server_addr;
    
    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }
    
    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip_address);
    
    // Set socket timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);

    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == 0) {
        printf("Port %d is open.\n", port);
    } else {
        printf("Port %d is closed.\n", port);
    }
    
    close(sock);
}

void scan_ports(const char *ip_address) {
    printf("Scanning ports from %d to %d on %s...\n", MIN_PORT, MAX_PORT, ip_address);
    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        scan_port(ip_address, port);
        // Limit the output to avoid flooding the terminal
        if (port % 1000 == 0) {
            printf("Scanned up to port %d.\n", port);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_instructions();
        return EXIT_FAILURE;
    }
    
    const char *ip_address = argv[1];
    
    // Check if the given IP address is valid
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip_address, &(sa.sin_addr));
    if (result == 0) {
        fprintf(stderr, "Invalid IP address: %s\n", ip_address);
        return EXIT_FAILURE;
    }
    
    scan_ports(ip_address);
    printf("Port scanning completed.\n");
    
    return EXIT_SUCCESS;
}