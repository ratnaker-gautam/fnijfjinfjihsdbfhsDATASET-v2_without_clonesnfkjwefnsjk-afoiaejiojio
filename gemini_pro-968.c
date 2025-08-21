//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <pthread.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define MAX_THREADS 10

// Structure to hold the port scanning results
typedef struct port_scan_result {
    int port;
    int status;
} port_scan_result;

// Function to scan a single port
void* scan_port(void* arg) {
    port_scan_result* result = (port_scan_result*)arg;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(result->port);

    int ret = connect(sockfd, (struct sockaddr*)&addr, sizeof(addr));
    if (ret == 0) {
        result->status = 1; // Port is open
    } else {
        result->status = 0; // Port is closed
    }

    close(sockfd);

    return NULL;
}

int main(int argc, char** argv) {
    // Get the IP address to scan
    char* ip_addr = argv[1];

    // Create an array of port scan results
    port_scan_result results[PORT_RANGE_END - PORT_RANGE_START + 1];

    // Create a thread pool to scan the ports
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    // Initialize the port scan results
    for (int i = 0; i < PORT_RANGE_END - PORT_RANGE_START + 1; i++) {
        results[i].port = PORT_RANGE_START + i;
        results[i].status = -1; // Unknown
    }

    // Scan the ports
    for (int i = PORT_RANGE_START; i <= PORT_RANGE_END; i++) {
        if (thread_count >= MAX_THREADS) {
            // Wait for a thread to finish
            pthread_join(threads[thread_count - 1], NULL);
            thread_count--;
        }

        // Create a thread to scan the port
        pthread_create(&threads[thread_count], NULL, scan_port, &results[i - PORT_RANGE_START]);
        thread_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the port scan results
    printf("Port Scan Results:\n");
    for (int i = 0; i < PORT_RANGE_END - PORT_RANGE_START + 1; i++) {
        printf("Port %d: %s\n", results[i].port, results[i].status ? "Open" : "Closed");
    }

    return 0;
}