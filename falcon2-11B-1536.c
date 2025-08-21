//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Surprise!
    printf("Welcome to the Port Scanner!\n");

    // Get input
    char hostname[256];
    printf("Please enter the hostname or IP address: ");
    fgets(hostname, sizeof(hostname), stdin);
    hostname[strcspn(hostname, "\n")] = '\0'; // remove newline

    // Check if hostname is valid
    struct sockaddr_in sockaddr;
    if (inet_pton(AF_INET, hostname, &(sockaddr.sin_addr)) <= 0) {
        fprintf(stderr, "Invalid hostname or IP address\n");
        return 1;
    }

    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Failed to create socket\n");
        return 1;
    }

    // Connect to host
    if (connect(sock, (struct sockaddr*)&sockaddr, sizeof(sockaddr)) < 0) {
        fprintf(stderr, "Failed to connect to host\n");
        return 1;
    }

    // Surprise!
    printf("Now scanning ports...\n");

    // Scan ports
    for (int port = 1; port <= 65535; port++) {
        int status = connect(sock, (struct sockaddr*)&sockaddr, sizeof(sockaddr));
        if (status == 0) {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }
    }

    // Close socket
    close(sock);

    return 0;
}