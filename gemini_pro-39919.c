//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 100

// Define the thread function for port scanning
void *port_scanner(void *arg) {
    // Get the port number from the argument
    int port = *(int *)arg;

    // Create a socket for the port scan
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        pthread_exit(NULL);
    }

    // Set the socket timeout to 1 second
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout)) == -1) {
        perror("setsockopt");
        pthread_exit(NULL);
    }

    // Create the sockaddr_in structure for the port scan
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the port
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
        // The port is open
        printf("Port %d is open\n", port);
    }

    // Close the socket
    close(sockfd);

    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main() {
    // Create an array of ports to scan
    int ports[MAX_PORTS];
    for (int i = 0; i < MAX_PORTS; i++) {
        ports[i] = i;
    }

    // Create a thread pool for the port scan
    pthread_t threads[MAX_PORTS];
    for (int i = 0; i < MAX_PORTS; i++) {
        if (pthread_create(&threads[i], NULL, port_scanner, (void *)&ports[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all the threads to finish
    for (int i = 0; i < MAX_PORTS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    // Exit the program
    exit(EXIT_SUCCESS);
}