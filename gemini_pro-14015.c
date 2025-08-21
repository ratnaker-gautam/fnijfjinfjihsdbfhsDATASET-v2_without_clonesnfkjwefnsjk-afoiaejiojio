//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define SERVER_IP "1.1.1.1"
#define SERVER_PORT 80
#define BUFFER_SIZE 1024

typedef struct {
    uint32_t start_time;
    uint32_t end_time;
    size_t bytes_received;
} test_result;

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    servaddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a request to the server
    char request[] = "GET / HTTP/1.1\r\nHost: " SERVER_IP "\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    char buffer[BUFFER_SIZE];
    size_t bytes_received = 0;
    test_result result;
    result.start_time = time(NULL);
    while ((bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        result.bytes_received += bytes_received;
    }
    result.end_time = time(NULL);
    if (bytes_received < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    // Calculate the download speed
    double elapsed_time = (double)(result.end_time - result.start_time);
    double download_speed = (double)result.bytes_received / elapsed_time;
    download_speed /= 1024; // Convert to KB/s

    // Print the results
    printf("Download speed: %.2f KB/s\n", download_speed);

    return EXIT_SUCCESS;
}