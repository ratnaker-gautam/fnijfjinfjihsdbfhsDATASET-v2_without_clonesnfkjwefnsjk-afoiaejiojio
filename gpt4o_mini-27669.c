//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define TIMEOUT 1

void print_banner() {
    printf("************************************\n");
    printf("*     C Port Scanner               *\n");
    printf("*   An Artistic Exploration        *\n");
    printf("************************************\n");
}

int scan_port(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;
  
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 0;
    }

    // Set timeout for the socket
    struct timeval tv;
    tv.tv_sec = TIMEOUT;  // 1 second
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
  
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    int result = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    close(sockfd);
  
    return (result == 0); // 0 means the port is open
}

void scan_ports(const char *ip) {
    printf("Scanning IP: %s\n", ip);
    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        if (scan_port(ip, port)) {
            printf("Port %d is OPEN\n", port);
        }
    }
}

void print_usage(const char *prog_name) {
    printf("Usage: %s <IP Address>\n", prog_name);
}

int main(int argc, char *argv[]) {
    print_banner();
  
    if (argc != 2) {
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip = argv[1];

    printf("Commencing the majestic journey...\n");
    clock_t start_time = clock();
    scan_ports(ip);
    clock_t end_time = clock();
  
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Scanning completed! Time taken: %.2f seconds\n", time_taken);

    printf("Thank you for venturing into the realm of ports.\n");
    return EXIT_SUCCESS;
}