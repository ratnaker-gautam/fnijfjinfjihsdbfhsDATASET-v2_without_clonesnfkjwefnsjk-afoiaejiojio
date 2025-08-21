//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <errno.h>
#include <time.h>

#define MAX_PORT 1024
#define TIMEOUT 1

void scan_port(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in target;
    
    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }
    
    // Set timeout for the connection
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    
    // Initialize the target struct
    memset(&target, 0, sizeof(target));
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    
    // Convert IP address from text to binary
    if (inet_pton(AF_INET, ip, &target.sin_addr) <= 0) {
        perror("Invalid address");
        close(sockfd);
        return;
    }
    
    // Attempt to connect to the port
    int connect_status = connect(sockfd, (struct sockaddr *)&target, sizeof(target));
    
    // Check if the connection succeeded
    if (connect_status < 0) {
        // The port is closed
        close(sockfd);
    } else {
        // The port is open
        printf("Port %d is open\n", port);
        close(sockfd);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip-address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *ip_address = argv[1];
    
    printf("Starting port scan on IP address: %s\n", ip_address);
    
    time_t start_time = time(NULL);
    
    for (int port = 1; port <= MAX_PORT; port++) {
        scan_port(ip_address, port);
    }
    
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);
    
    printf("Port scan completed in %.2f seconds.\n", duration);
    
    return EXIT_SUCCESS;
}