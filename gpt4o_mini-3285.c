//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define DATA_SIZE 1024 * 1024 // 1 MB
#define NUM_THREADS 4

void *download_speed_test(void *arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *buffer = malloc(DATA_SIZE);
    if (!buffer) {
        perror("Failed to allocate buffer");
        return NULL;
    }
    
    // Connect to the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        free(buffer);
        return NULL;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        free(buffer);
        return NULL;
    }

    // Start time
    clock_t start_time = clock();
    size_t total_received = 0;

    // Download data
    while (total_received < DATA_SIZE) {
        ssize_t bytes_received = read(sockfd, buffer, DATA_SIZE - total_received);
        if (bytes_received <= 0) break;
        total_received += bytes_received;
    }

    // End time
    clock_t end_time = clock();
    close(sockfd);
    free(buffer);

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC; // seconds
    double speed_mbps = (total_received * 8) / (time_taken * 1024 * 1024); // Megabits per second

    printf("Download Speed: %.2f Mbps\n", speed_mbps);
    return NULL;
}

void *upload_speed_test(void *arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *buffer = malloc(DATA_SIZE);
    memset(buffer, 'A', DATA_SIZE); // Fill buffer with dummy data
    if (!buffer) {
        perror("Failed to allocate buffer");
        return NULL;
    }

    // Connect to the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        free(buffer);
        return NULL;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        free(buffer);
        return NULL;
    }

    // Start time
    clock_t start_time = clock();
    size_t total_sent = 0;

    // Upload data
    while (total_sent < DATA_SIZE) {
        ssize_t bytes_sent = send(sockfd, buffer + total_sent, DATA_SIZE - total_sent, 0);
        if (bytes_sent <= 0) break;
        total_sent += bytes_sent;
    }

    // End time
    clock_t end_time = clock();
    close(sockfd);
    free(buffer);

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC; // seconds
    double speed_mbps = (total_sent * 8) / (time_taken * 1024 * 1024); // Megabits per second

    printf("Upload Speed: %.2f Mbps\n", speed_mbps);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Start download speed tests
    for (int i = 0; i < NUM_THREADS / 2; i++) {
        pthread_create(&threads[i], NULL, download_speed_test, NULL);
    }

    // Start upload speed tests
    for (int i = NUM_THREADS / 2; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, upload_speed_test, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}