//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define TIMEOUT 1
#define MAX_PORT 65535

void check_port(int port, const char *ip) {
    int sock;
    struct sockaddr_in server;
    
    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Cannot create socket");
        return;
    }

    // Set the timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    
    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);
    
    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        // Port is closed
        printf("Port %d: Closed... Or is it?! 😱\n", port);
    } else {
        // Port is open - surprise!
        printf("Port %d: Open! 🎉 It's a party! 🎉\n", port);
    }
    
    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip = argv[1];
    
    // Surprise! Starting the scan!

    printf("🔍 Scanning ports on %s... Hold on tight! 🔍\n", ip);
    
    for (int port = 1; port <= MAX_PORT; port++) {
        check_port(port, ip);
        
        // Allow some time before checking the next port
        usleep(5000); // 5 ms delay to avoid spamming
    }
    
    printf("🚀 Scan complete! Phew, that was intense! 🚀\n");
    
    return 0;
}