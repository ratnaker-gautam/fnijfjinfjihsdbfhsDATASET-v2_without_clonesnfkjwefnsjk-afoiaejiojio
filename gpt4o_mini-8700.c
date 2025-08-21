//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_IP "speed.hetzner.de" // You can change this to your preferred speed test server
#define SERVER_PORT 80
#define TEST_SIZE 1024 * 1024 // 1MB of data

int connect_to_server(const char *server_ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

void perform_speed_test(int sockfd) {
    char request[1024];
    char *buffer = malloc(TEST_SIZE);
    if (!buffer) {
        perror("Memory allocation failed");
        close(sockfd);
        return;
    }

    snprintf(request, sizeof(request),
             "GET /1MB.bin HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n\r\n", SERVER_IP);

    // Start the timer
    clock_t start_time = clock();

    // Send request
    write(sockfd, request, strlen(request));

    // Read response
    long total_read = 0;
    int bytes;
    while ((bytes = read(sockfd, buffer + total_read, TEST_SIZE - total_read)) > 0) {
        total_read += bytes;
        if (total_read >= TEST_SIZE) break;
    }

    clock_t end_time = clock();
    free(buffer);
    close(sockfd);

    if (total_read <= 0) {
        printf("Failed to read data.\n");
        return;
    }

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC; 
    double speed_mbps = (total_read * 8.0) / (time_taken * 1000000.0);

    printf("Download speed: %.2f Mbps\n", speed_mbps);
}

int main() {
    int sockfd = connect_to_server(SERVER_IP, SERVER_PORT);
    if (sockfd >= 0) {
        perform_speed_test(sockfd);
    }

    return 0;
}