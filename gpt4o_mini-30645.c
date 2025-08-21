//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_ADDRESS "speed.hetzner.de" // Example speed test server
#define PORT 80
#define BUFFER_SIZE 8192
#define TEST_FILE "/100MB.bin" // Replace with the path to a local test file on the server

void perform_download_test(int sockfd) {
    char buffer[BUFFER_SIZE];
    size_t received_bytes = 0;
    double elapsed_time;
    struct timespec start, end;

    // Send the HTTP GET request
    snprintf(buffer, sizeof(buffer), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", TEST_FILE, SERVER_ADDRESS);
    write(sockfd, buffer, strlen(buffer));

    // Start the timer
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Read data from the socket
    while (1) {
        ssize_t bytes = read(sockfd, buffer, sizeof(buffer));
        if (bytes <= 0) break;
        received_bytes += bytes;
    }

    // Stop the timer
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Downloaded %zu bytes in %.2f seconds\n", received_bytes, elapsed_time);
    double speed_mbps = (received_bytes * 8) / (elapsed_time * 1000000);
    printf("Download Speed: %.2f Mbps\n", speed_mbps);
}

void perform_upload_test() {
    // This function will just simulate an upload speed test
    // In a real application, a server-side service would be needed to accept uploads.

    const char *dummy_data = "This is a dummy upload test string. ";
    int num_uploads = 5000; // Number of packets
    size_t total_bytes = strlen(dummy_data) * num_uploads;
    double elapsed_time;
    struct timespec start, end;

    // Start the timer
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for(int i = 0; i < num_uploads; i++) {
        // Simulate sending data (here, we just sleep to emulate the time)
        usleep(100); // Simulate some delay for each upload packet
    }

    // Stop the timer
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("Uploaded %zu bytes in %.2f seconds\n", total_bytes, elapsed_time);
    double speed_mbps = (total_bytes * 8) / (elapsed_time * 1000000);
    printf("Upload Speed: %.2f Mbps\n", speed_mbps);
}

int main() {
    int sockfd;
    struct sockaddr_in server_address;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("5.9.146.200"); // IP of speed.hetzner.de

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Perform download test
    perform_download_test(sockfd);

    // Closing the socket before upload test
    close(sockfd);
    
    printf("\nSimulating upload test...\n");
    perform_upload_test();

    return EXIT_SUCCESS;
}