//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>
#include <stdbool.h>

#define START_PORT 1
#define END_PORT 1024

void scan_port(const char *ip_address, int port) {
    int sock;
    struct sockaddr_in server;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, ip_address, &server.sin_addr);

    // Set a timeout for the connection attempt
    struct timeval timeout;
    timeout.tv_sec = 1;  // 1 second
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open\n", port);
    }
    
    close(sock);  // Close the socket
}

bool is_valid_ip(const char *ip_address) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ip_address, &(sa.sin_addr)) != 0;
}

int main() {
    char ip_address[16];
    
    printf("Enter the IP address to scan (e.g., 192.168.1.1): ");
    scanf("%15s", ip_address);

    if (!is_valid_ip(ip_address)) {
        fprintf(stderr, "Invalid IP address format.\n");
        return EXIT_FAILURE;
    }

    printf("Scanning open ports on %s...\n", ip_address);

    for (int port = START_PORT; port <= END_PORT; port++) {
        scan_port(ip_address, port);
    }

    printf("Port scanning completed!\n");
    return EXIT_SUCCESS;
}