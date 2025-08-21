//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_RECURSION_DEPTH 5
#define MONITOR_TIME_INTERVAL 1 // in seconds

typedef struct {
    float packet_loss;  // Percentage of packet loss
    float latency;      // Latency in ms
} NetworkStats;

void simulateNetworkStats(NetworkStats *stats) {
    // Simulate random network statistics
    stats->packet_loss = (rand() % 100); // Random packet loss between 0% to 100%
    stats->latency = (rand() % 200);       // Random latency between 0ms to 200ms
}

void displayNetworkStats(NetworkStats stats, int depth) {
    if (depth >= MAX_RECURSION_DEPTH) {
        return; // Stop recursion if max depth is reached
    }

    // Print the simulated network statistics
    printf("Monitoring Network Stats (Depth %d):\n", depth);
    printf("Packet Loss: %.2f%%\n", stats.packet_loss);
    printf("Latency: %.2f ms\n", stats.latency);
    printf("=====================================\n");

    // Sleep for a defined interval before the next monitoring
    sleep(MONITOR_TIME_INTERVAL);

    // Simulate new network statistics for the next depth
    NetworkStats newStats;
    simulateNetworkStats(&newStats);
    
    // Recursive call to display network stats with increased depth
    displayNetworkStats(newStats, depth + 1);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Initial setup for network stats
    NetworkStats initialStats;
    simulateNetworkStats(&initialStats);
    
    // Start the recursive monitoring
    displayNetworkStats(initialStats, 0);

    return 0;
}