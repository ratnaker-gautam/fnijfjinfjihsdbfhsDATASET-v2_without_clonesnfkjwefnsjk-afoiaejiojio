//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_PORT 65535
#define TIMEOUT 1

void timeout_handler(int signal) {
    // Handle the timeout for connection attempt
    return;
}

int scan_port(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        return 0;
    }

    // Configure timeout settings
    struct timeval tv;
    tv.tv_sec = TIMEOUT; // Timeout in seconds
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));

    // Prepare server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    // Attempt to connect
    int result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    close(sockfd);

    return result == 0; // Return true on successful connection
}

void print_banner() {
    printf(" welcome to the wasteland port scanner  \n");
    printf("     in the aftermath of civilization    \n");
    printf(" scanning the remnants of the digital age \n");
    printf("  searching for open ports... it’s dangerous  \n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *target_ip = argv[1];
    print_banner();

    for (int port = 1; port <= MAX_PORT; port++) {
        if (scan_port(target_ip, port)) {
            printf("Port %d: OPEN\n", port);
        } else {
            printf("Port %d: CLOSED\n", port);
        }
    }

    printf(" scanning complete...  \n");
    return 0;
}