//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define INTERFACE "eth0" // Change to your interface name

typedef struct {
    char *interface;
    double packet_loss;
    double latency; // in milliseconds
    double jitter;  // in milliseconds
} QoSStats;

// Function to get packet loss
double get_packet_loss() {
    // This is a stub function for demonstration
    return rand() % 10; // returning random values for packet loss 0-9%
}

// Function to simulate fetching latency
double get_latency() {
    // This is a stub function for demonstration
    return (double)(rand() % 100) + (rand() % 1000) / 1000.0; // Simulated latency in ms
}

// Function to calculate jitter
double get_jitter(double *latencies, int count) {
    double mean = 0.0, jitter = 0.0;

    for (int i = 0; i < count; i++) {
        mean += latencies[i];
    }
    mean /= count;

    for (int i = 0; i < count; i++) {
        jitter += (latencies[i] - mean) * (latencies[i] - mean);
    }
    return sqrt(jitter / count); // Return the standard deviation as jitter
}

// Function to print QoS statistics
void print_qos_stats(QoSStats stats) {
    printf("QoS Statistics for interface %s:\n", stats.interface);
    printf("Packet Loss: %.2f%%\n", stats.packet_loss);
    printf("Latency: %.2f ms\n", stats.latency);
    printf("Jitter: %.2f ms\n", stats.jitter);
}

int main() {
    QoSStats stats;
    stats.interface = INTERFACE;
    
    // Buffer to hold latency samples
    double latencies[10] = {0};
    int latency_count = 0;

    // Monitor QoS continuously
    while (1) {
        // Simulate collecting QoS stats
        stats.packet_loss = get_packet_loss();
        stats.latency = get_latency();
        
        // Store the latency for jitter calculation
        latencies[latency_count % 10] = stats.latency;
        latency_count++;

        // Calculate jitter only when we have enough data points
        if (latency_count >= 10) {
            stats.jitter = get_jitter(latencies, 10);
        } else {
            stats.jitter = 0.0; // Not enough data points for jitter
        }

        // Print the statics
        print_qos_stats(stats);

        // Sleep for a while before next check
        sleep(5); // Check every 5 seconds
    }

    return 0;
}