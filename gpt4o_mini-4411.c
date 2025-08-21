//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_IP "YOUR_SERVER_IP" // Replace with actual server IP
#define SERVER_PORT 5001
#define BUFFER_SIZE 1024

// Function to calculate the elapsed time in seconds
double getElapsedTime(struct timeval start, struct timeval end) {
    return ((end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6);
}

// Function to initialize socket
int initSocket() {
    int sockfd;
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to connect to a server
void connectToServer(int sockfd, struct sockaddr_in *server_addr) {
    memset(server_addr, 0, sizeof(*server_addr));
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr->sin_addr);

    if (connect(sockfd, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }
}

// Function to send and receive data to measure speed
void performSpeedTest(int sockfd) {
    char *buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Error allocating buffer");
        exit(EXIT_FAILURE);
    }

    struct timeval start, end;
    size_t bytesSent = 0, totalBytes = 0;
    int toSend = BUFFER_SIZE;

    // Warm-up phase
    for (int i = 0; i < 10; i++) {
        send(sockfd, buffer, toSend, 0);
    }

    // Measurement phase
    gettimeofday(&start, NULL);
    for (int i = 0; i < 100; i++) {
        ssize_t sent = send(sockfd, buffer, toSend, 0);
        if (sent < 0) {
            perror("Error sending data");
            free(buffer);
            exit(EXIT_FAILURE);
        }
        bytesSent += sent;
        totalBytes += sent;
        
        // Receive the acknowledgment
        ssize_t received = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (received < 0) {
            perror("Error receiving data");
            free(buffer);
            exit(EXIT_FAILURE);
        }
    }
    gettimeofday(&end, NULL);
    
    // Calculate speed
    double elapsedTime = getElapsedTime(start, end);
    double speedMbps = (totalBytes * 8 / 1e6) / elapsedTime;

    printf("Elapsed Time: %.2f seconds\n", elapsedTime);
    printf("Total Data Transferred: %zu bytes\n", totalBytes);
    printf("Speed: %.2f Mbps\n", speedMbps);
    
    free(buffer);
}

// Main function
int main() {
    struct sockaddr_in server_addr;
    int sockfd = initSocket();
    connectToServer(sockfd, &server_addr);

    printf("Starting Internet Speed Test...\n");
    performSpeedTest(sockfd);
    
    close(sockfd);
    printf("Speed Test Completed!\n");
    return 0;
}