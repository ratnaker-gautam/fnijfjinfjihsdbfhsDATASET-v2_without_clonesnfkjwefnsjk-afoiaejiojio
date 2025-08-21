//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define MONITOR_DURATION 10

typedef struct {
    char protocol[16];
    int latency;
    int packet_loss;
    int jitter;
} QoSMetrics;

void printMetrics(QoSMetrics metrics) {
    printf("Protocol: %s\n", metrics.protocol);
    printf("Latency: %d ms\n", metrics.latency);
    printf("Packet Loss: %d%%\n", metrics.packet_loss);
    printf("Jitter: %d ms\n", metrics.jitter);
}

void simulateQoS(QoSMetrics* metrics) {
    srand(time(NULL));

    // Randomly fill metrics for demo purposes
    const char* protocols[] = {"TCP", "UDP", "ICMP"};
    strcpy(metrics->protocol, protocols[rand() % 3]);
    metrics->latency = rand() % 200;  // Simulating latency between 0-200 ms
    metrics->packet_loss = rand() % 100;  // Simulating packet loss percentage
    metrics->jitter = rand() % 50;  // Simulating jitter between 0-50 ms
}

int main() {
    QoSMetrics metrics;

    printf("Starting QoS Monitoring...\n");
    for (int i = 0; i < MONITOR_DURATION; i++) {
        simulateQoS(&metrics);
        printf("Monitoring Interval %d:\n", i + 1);
        printMetrics(metrics);
        printf("-------------------------------------------------\n");
        sleep(1);  // Wait 1 second before the next measurement
    }

    printf("QoS Monitoring Finished. Thank you for participating!\n");
    return 0;
}