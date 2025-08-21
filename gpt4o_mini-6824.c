//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define MIN_PORT 1
#define MAX_PORT 65535
#define TIMEOUT 1

void scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in target;
    struct timeval tv;
    
    // Creating socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sock < 0) {
        perror("Socket creation failed");
        return;
    }
    
    // Set socket timeout
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    
    // Set target address
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    inet_pton(AF_INET, ip, &target.sin_addr);
    
    // Attempt to connect
    if (connect(sock, (struct sockaddr*)&target, sizeof(target)) >= 0) {
        printf("🎉 Port %d is OPEN! 🎉\n", port);
    } else {
        // Connection failed, do nothing; port is closed
    }
    
    // Close socket
    close(sock);
}

int main() {
    char ip[16];
    int port;
    
    printf("Welcome to the Happy Port Scanner! 🌈\n");
    printf("Please enter the IP address to scan (e.g., 192.168.1.1): ");
    scanf("%15s", ip);
    
    // Display instructions
    printf("Let's begin scanning all ports from %d to %d on %s!\n", MIN_PORT, MAX_PORT, ip);
    
    // Scan ports
    for (port = MIN_PORT; port <= MAX_PORT; port++) {
        scan_port(ip, port);
        // Pause for a moment to avoid flooding the output
        usleep(5000); // Sleep for 5 milliseconds for better output readability
    }
    
    printf("🎊 Scanning completed! 🎊\n");
    printf("Thank you for using the Happy Port Scanner! 🌟\n");
    
    return 0;
}