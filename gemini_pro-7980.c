//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define SIZE 1024

int main() {
    char *host = "localhost";
    char *path = "/";
    int sockfd, n;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        exit(1);
    }

    // Initialize the sockaddr_in structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(host);
    servaddr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send the request
    char *request = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the response
    char response[SIZE];
    memset(response, 0, SIZE);
    if ((n = recv(sockfd, response, SIZE, 0)) == -1) {
        perror("recv");
        exit(1);
    }

    // Close the socket
    if (close(sockfd) == -1) {
        perror("close");
        exit(1);
    }

    // Parse the response and calculate the speed
    char *start = strstr(response, "Content-Length: ");
    if (start == NULL) {
        printf("Could not find Content-Length header\n");
        exit(1);
    }
    start += strlen("Content-Length: ");
    int content_length = atoi(start);

    char *end = strstr(response, "\r\n\r\n");
    if (end == NULL) {
        printf("Could not find end of headers\n");
        exit(1);
    }
    end += 4;

    int body_length = strlen(end);
    if (body_length != content_length) {
        printf("Body length does not match Content-Length header\n");
        exit(1);
    }

    struct timespec start_time, end_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);
    while (recv(sockfd, response, SIZE, 0) > 0);
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;
    double speed = (body_length / 1024.0) / elapsed_time;

    printf("Speed: %.2f MB/s\n", speed);

    return 0;
}