//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <netdb.h>

#define MAX_PAYLOAD_SIZE 1024*1024*10

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <server_ip_address>\n", argv[0]);
        return 1;
    }

    int sockfd, n, bytes_received, total_bytes_received = 0;
    char buffer[MAX_PAYLOAD_SIZE];
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000);

    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    clock_t start_time = clock();

    while ((n = read(sockfd, buffer, MAX_PAYLOAD_SIZE)) > 0) {
        total_bytes_received += n;
        bytes_received += n;
        if (bytes_received >= MAX_PAYLOAD_SIZE) {
            clock_t end_time = clock();
            double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
            double throughput = (double)total_bytes_received / elapsed_time;
            printf("Throughput: %.2f MB/s\n", throughput / (1024*1024));
            total_bytes_received = 0;
            start_time = clock();
            bytes_received = 0;
        }
    }

    if (n < 0) {
        perror("read");
        return 1;
    }

    close(sockfd);

    return 0;
}