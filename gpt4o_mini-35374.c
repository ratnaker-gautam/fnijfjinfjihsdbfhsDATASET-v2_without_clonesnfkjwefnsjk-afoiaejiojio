//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define TIMEOUT 1
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define THREAD_COUNT 100

typedef struct {
    char *ip;
    int port;
} port_scan_args_t;

void* check_port(void *arguments) {
    port_scan_args_t *args = (port_scan_args_t*)arguments;
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Could not create socket");
        pthread_exit(NULL);
    }

    // Set timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT; // Set timeout
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(args->port);

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, args->ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Try to connect to the port
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
        printf("Port %d is open on %s\n", args->port, args->ip);
    } else {
        // Uncomment to see error on closed ports
        // perror("Port closed");
    }

    // Close the socket
    close(sockfd);
    pthread_exit(NULL);
}

void scan_ports(char *ip) {
    pthread_t threads[THREAD_COUNT];
    port_scan_args_t args[THREAD_COUNT];

    int current_thread = 0;

    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        args[current_thread].ip = ip;
        args[current_thread].port = port;

        if (pthread_create(&threads[current_thread], NULL, check_port, (void *)&args[current_thread]) != 0) {
            perror("Failed to create thread");
        }

        current_thread++;
        if (current_thread == THREAD_COUNT || port == PORT_RANGE_END) {
            for (int i = 0; i < current_thread; i++) {
                pthread_join(threads[i], NULL);
            }
            current_thread = 0;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *ip_address = argv[1];
    
    printf("Starting port scan on %s...\n", ip_address);
    scan_ports(ip_address);
    printf("Port scan completed.\n");

    return EXIT_SUCCESS;
}