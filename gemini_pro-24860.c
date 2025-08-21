//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Maximum number of ports to scan
#define MAX_PORTS 100

// Structure to store the port scan results
typedef struct port_scan_result {
    int port;
    int status;
} port_scan_result;

// Function to scan a single port
void* scan_port(void* arg) {
    // Get the port number from the argument
    int port = *(int*)arg;

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the socket timeout
    struct timeval timeout;
    timeout.tv_sec = 1;  // 1 second timeout
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
        perror("setsockopt");
        exit(1);
    }

    // Connect to the port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(port);
    int ret = connect(sockfd, (struct sockaddr*)&addr, sizeof(addr));

    // Free the argument
    free(arg);

    // Store the port scan result
    port_scan_result result;
    result.port = port;
    result.status = ret == 0 ? 1 : 0;

    // Close the socket
    close(sockfd);

    // Return the port scan result
    return &result;
}

// Main function
int main() {
    // Create an array of ports to scan
    int ports[MAX_PORTS];
    for (int i = 0; i < MAX_PORTS; i++) {
        ports[i] = i + 1;
    }

    // Create a thread pool
    pthread_t threads[MAX_PORTS];

    // Start the threads
    for (int i = 0; i < MAX_PORTS; i++) {
        // Allocate memory for the argument
        int* arg = malloc(sizeof(int));
        *arg = ports[i];

        // Create the thread
        if (pthread_create(&threads[i], NULL, scan_port, arg) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Join the threads
    port_scan_result* results[MAX_PORTS];
    for (int i = 0; i < MAX_PORTS; i++) {
        if (pthread_join(threads[i], (void**)&results[i]) != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    // Print the port scan results
    printf("Port Scan Results:\n");
    for (int i = 0; i < MAX_PORTS; i++) {
        printf("Port %d: %s\n", results[i]->port, results[i]->status ? "Open" : "Closed");
    }

    return 0;
}