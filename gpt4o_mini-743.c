//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define TARGET_IP "8.8.8.8" // Google DNS for monitoring
#define TARGET_PORT 53 // DNS service port
#define NUM_PINGS 5 // Number of pings
#define BUFFER_SIZE 1024

typedef struct {
    double latency;
    int packet_loss;
    double throughput;
} QoSMetrics;

void ping(const char *ip, QoSMetrics *metrics);
void print_summary(QoSMetrics metrics);
double calculate_average_latency(double total_latency, int count);

int main(void) {
    QoSMetrics metrics = {0};
    metrics.packet_loss = 0;

    printf("Starting network QoS monitor...\n");

    for (int i = 0; i < NUM_PINGS; i++) {
        ping(TARGET_IP, &metrics);
        sleep(1); // Wait 1 second between each ping
    }

    print_summary(metrics);
    
    return 0;
}

void ping(const char *ip, QoSMetrics *metrics) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    struct timespec start, end;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(TARGET_PORT);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    clock_gettime(CLOCK_MONOTONIC, &start);
    ssize_t sent_bytes = sendto(sockfd, "ping", strlen("ping"), 0, 
                                 (struct sockaddr*)&server_addr, sizeof(server_addr));

    if (sent_bytes < 0) {
        metrics->packet_loss++;
        perror("Ping failed");
        close(sockfd);
        return;
    }

    socklen_t addr_len = sizeof(server_addr);
    ssize_t recv_bytes = recvfrom(sockfd, buffer, BUFFER_SIZE, 0,
                                   (struct sockaddr*)&server_addr, &addr_len);

    clock_gettime(CLOCK_MONOTONIC, &end);

    double latency = (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    metrics->latency += latency;
    metrics->throughput += recv_bytes > 0 ? recv_bytes * 8.0 / (latency/1e9) : 0; // bits per second

    if (recv_bytes <= 0) {
        metrics->packet_loss++;
        printf("Packet lost in ping to %s\n", ip);
    } else {
        printf("Ping to %s succeeded, Latency: %.2f ns, Throughput: %.2f bps\n", 
               ip, latency, metrics->throughput);
    }
    
    close(sockfd);
}

double calculate_average_latency(double total_latency, int count) {
    return count ? total_latency / count : 0.0;
}

void print_summary(QoSMetrics metrics) {
    printf("\nQoS Summary:\n");
    printf("Total Pings: %d\n", NUM_PINGS);
    printf("Average Latency: %.2f ns\n", calculate_average_latency(metrics.latency, NUM_PINGS - metrics.packet_loss));
    printf("Packet Loss: %d/%d (%.2f%%)\n", metrics.packet_loss, NUM_PINGS, 
           (metrics.packet_loss / (double)NUM_PINGS) * 100);
    printf("Average Throughput: %.2f bps\n", metrics.throughput / (NUM_PINGS - metrics.packet_loss));
}