//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <errno.h>

#define MAX_PORT 65535
#define MIN_PORT 1

void scan_port(const char *ip, int port);
void port_scanner_recursive(const char *ip, int start_port, int end_port);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip_address = argv[1];
    port_scanner_recursive(ip_address, MIN_PORT, MAX_PORT);

    return 0;
}

void scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return;
    }

    // Set socket timeout options
    struct timeval timeout;
    timeout.tv_sec = 1; // set timeout to 1 second
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    
    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
        printf("Port %d is open on %s\n", port, ip);
    }

    close(sock);
}

void port_scanner_recursive(const char *ip, int start_port, int end_port) {
    if (start_port > end_port) {
        return;
    }

    // Scan the current port
    scan_port(ip, start_port);

    // Recursively scan the next port
    port_scanner_recursive(ip, start_port + 1, end_port);
}