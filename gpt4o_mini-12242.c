//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/select.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define TIME_INTERVAL 2 // Interval to report QoS statistics in seconds

typedef struct {
    int total_packets_sent;
    int total_packets_received;
    float latency_sum; // In milliseconds
    float jitter_sum; // In milliseconds
} QoSStats;

QoSStats qos_stats;

void signal_handler(int sig) {
    printf("\nTerminating the QoS monitor...\n");
    printf("Total packets sent: %d\n", qos_stats.total_packets_sent);
    printf("Total packets received: %d\n", qos_stats.total_packets_received);
    printf("Average latency: %.2f ms\n",
           qos_stats.total_packets_received > 0 ? qos_stats.latency_sum / qos_stats.total_packets_received : 0);
    printf("Average jitter: %.2f ms\n",
           qos_stats.total_packets_received > 1 ? qos_stats.jitter_sum / (qos_stats.total_packets_received - 1) : 0);
    exit(0);
}

void calculate_jitter(float* latencies, int count, float* jitter) {
    if (count < 2) {
        *jitter = 0;
        return;
    }
    
    *jitter = 0;
    for (int i = 1; i < count; i++) {
        float diff = latencies[i] - latencies[i - 1];
        if(diff < 0) diff = -diff; // Absolute value
        *jitter += diff;
    }
    *jitter /= (count - 1); // Average of jitter
}

int main() {
    signal(SIGINT, signal_handler);

    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addr_len = sizeof(client_addr);
    float latencies[BUFFER_SIZE];
    int latency_count = 0;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept from any IP address
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return -1;
    }

    printf("QoS monitor listening on port %d...\n", PORT);

    while (1) {
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr*)&client_addr, &addr_len);
        if (n < 0) {
            perror("Receive failed");
            continue;
        }

        // Process received packet
        qos_stats.total_packets_received++;
        qos_stats.total_packets_sent++; // Simulate sending packets
        float latency = (float) (rand() % 100); // Simulated latency value
        latencies[latency_count++] = latency;
        qos_stats.latency_sum += latency;

        if (latency_count >= 2) {
            float jitter;
            calculate_jitter(latencies, latency_count, &jitter);
            qos_stats.jitter_sum += jitter;
        }

        // Log every TIME_INTERVAL seconds
        sleep(TIME_INTERVAL);
    }

    close(sockfd);
    return 0;
}