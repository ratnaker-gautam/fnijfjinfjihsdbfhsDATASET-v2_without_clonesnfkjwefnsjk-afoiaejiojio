//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>

#define TIMEOUT 1 // Timeout for receiving a response
#define MAX_PORT 65535
#define MIN_PORT 1

// Function to check if a port is open
int is_port_open(const char* ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;
    struct timeval tv;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 0;
    }

    // Set timeout for the socket
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv) < 0) {
        perror("setsockopt failed");
        close(sockfd);
        return 0;
    }
    
    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sockfd);
        return 0;
    }
    
    // Attempt to connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        return 0; // Port is closed
    }
    
    // Port is open
    close(sockfd);
    return 1;
}

// Helper function to print results
void print_port_status(const char* ip, int port, int open) {
    if (open) {
        printf("Port %d is OPEN on %s\n", port, ip);
    } else {
        printf("Port %d is CLOSED on %s\n", port, ip);
    }
}

// Main function to scan the ports
void scan_ports(const char* ip) {
    printf("Scanning ports on IP: %s\n", ip);
    
    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        int open = is_port_open(ip, port);
        print_port_status(ip, port, open);
        // Optional: Add a delay between scans to reduce network load
        usleep(1000); // Sleep for 1 ms
    }
    
    printf("Scan complete for IP: %s\n", ip);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    const char* ip_address = argv[1];
    scan_ports(ip_address);
    
    return 0;
}