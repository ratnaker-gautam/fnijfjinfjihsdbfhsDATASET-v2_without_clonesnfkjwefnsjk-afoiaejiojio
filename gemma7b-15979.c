//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

typedef struct QoS_Metrics {
    int packets_sent;
    int packets_received;
    int bytes_sent;
    int bytes_received;
    float latency;
} QoS_Metrics;

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_PACKET_SIZE];
    QoS_Metrics metrics;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    server_addr.sin_port = htons(8080);
    server_addr.sin_family = AF_INET;
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // QoS metrics initialization
    metrics.packets_sent = 0;
    metrics.packets_received = 0;
    metrics.bytes_sent = 0;
    metrics.bytes_received = 0;
    metrics.latency = 0.0f;

    // Data transfer
    while (1) {
        int bytes_read = read(newsockfd, buffer, MAX_PACKET_SIZE);
        if (bytes_read == 0) {
            break;
        }
        metrics.packets_received++;
        metrics.bytes_received += bytes_read;

        int bytes_written = write(newsockfd, buffer, bytes_read);
        metrics.packets_sent++;
        metrics.bytes_sent += bytes_written;

        // Latency measurement
        struct timeval tv_start, tv_end;
        gettimeofday(&tv_start, NULL);
        write(newsockfd, buffer, bytes_read);
        gettimeofday(&tv_end, NULL);
        metrics.latency = (tv_end.tv_sec - tv_start.tv_sec) * 1000 + (tv_end.tv_usec - tv_start.tv_usec) / 1000.0f;
    }

    // Print QoS metrics
    printf("Packets sent: %d\n", metrics.packets_sent);
    printf("Packets received: %d\n", metrics.packets_received);
    printf("Bytes sent: %d\n", metrics.bytes_sent);
    printf("Bytes received: %d\n", metrics.bytes_received);
    printf("Latency: %.2f ms\n", metrics.latency);

    // Close connections
    close(sockfd);
    close(newsockfd);

    return 0;
}