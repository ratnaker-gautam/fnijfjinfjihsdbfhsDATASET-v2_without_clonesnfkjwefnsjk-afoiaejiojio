//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <pthread.h>
#include <unistd.h>

// Define the maximum number of threads and ports
#define MAX_THREADS 10
#define MAX_PORTS 100

// Structure to hold port scan results
typedef struct port_scan_result {
    int port;
    int status;
} port_scan_result;

// Function to scan a single port
void* scan_port(void* arg) {
    port_scan_result* result = (port_scan_result*)arg;

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the socket address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(result->port);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the port
    int connfd = connect(sockfd, (struct sockaddr*)&addr, sizeof(addr));

    // Check if the connection was successful
    if (connfd == -1) {
        result->status = 0;
    } else {
        result->status = 1;
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return NULL;
}

int main(int argc, char** argv) {
    // Check if the user provided an IP address
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    char* ip_address = argv[1];

    // Create a thread pool
    pthread_t threads[MAX_THREADS];

    // Create port scan results
    port_scan_result results[MAX_PORTS];

    // Scan the ports
    for (int i = 0; i < MAX_PORTS; i++) {
        results[i].port = i + 1;
        results[i].status = -1;
        pthread_create(&threads[i], NULL, scan_port, &results[i]);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the scan results
    printf("Port Scan Results for %s:\n", ip_address);
    for (int i = 0; i < MAX_PORTS; i++) {
        if (results[i].status == 1) {
            printf("Port %d: Open\n", results[i].port);
        } else {
            printf("Port %d: Closed\n", results[i].port);
        }
    }

    return 0;
}