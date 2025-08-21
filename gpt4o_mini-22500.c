//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PORT 65535
#define SCAN_TIMEOUT 1

void scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in server;

    // Create a socket for scanning
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Could not create socket\n");
        return;
    }

    // Set up the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);

    // Set the timeout for the socket
    struct timeval tv;
    tv.tv_sec = SCAN_TIMEOUT;
    tv.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);

    // Attempt to connect to the port
    int connect_result = connect(sock, (struct sockaddr *)&server, sizeof(server));
    
    if (connect_result == 0) {
        printf("Port %d is open on %s\n", port, ip);
    } else {
        printf("Port %d is closed on %s\n", port, ip);
    }

    // Close the socket
    close(sock);
}

void list_open_ports(const char *ip) {
    printf("Scanning ports on %s... \n", ip);
    for (int port = 1; port <= MAX_PORT; port++) {
        scan_port(ip, port);
    }
    printf("Finished scanning ports on %s.\n", ip);
}

int main(int argc, char *argv[]) {
    // Check if IP address is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip_address = argv[1];

    // List open ports for the provided IP
    list_open_ports(ip_address);

    return 0;
}