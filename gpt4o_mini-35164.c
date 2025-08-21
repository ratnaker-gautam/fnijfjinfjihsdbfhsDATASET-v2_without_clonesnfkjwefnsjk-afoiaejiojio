//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define SERVER_IP "ipv4.google.com" // Example server for speed test
#define SERVER_PORT 80
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

double get_time_difference(struct timeval start, struct timeval end) {
    return ((end.tv_sec - start.tv_sec) * 1000000 + 
            (end.tv_usec - start.tv_usec)) / 1000000.0;
}

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }
    return sockfd;
}

struct sockaddr_in get_server_address() {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    return server_addr;
}

void download_test(int sockfd) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    long total_bytes = 0;
    struct timeval start_time, end_time;

    gettimeofday(&start_time, NULL);

    // Send a simple HTTP GET request
    char *request = "GET / HTTP/1.1\r\nHost: " SERVER_IP "\r\nConnection: close\r\n\r\n";
    write(sockfd, request, strlen(request));

    // Receive the response
    while ((bytes_read = read(sockfd, buffer, sizeof(buffer))) > 0) {
        total_bytes += bytes_read;
    }

    gettimeofday(&end_time, NULL);
    double elapsed = get_time_difference(start_time, end_time);
    double speed_mbps = (total_bytes * 8) / (elapsed * 1e6); // Convert to Mbps

    printf("Downloaded %ld bytes in %.2f seconds (Speed: %.2f Mbps)\n", 
           total_bytes, elapsed, speed_mbps);
}

int main() {
    int sockfd = create_socket();

    struct sockaddr_in server_addr = get_server_address();

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    printf("Connected to %s on port %d\n", SERVER_IP, SERVER_PORT);
    download_test(sockfd);

    close(sockfd);
    return 0;
}