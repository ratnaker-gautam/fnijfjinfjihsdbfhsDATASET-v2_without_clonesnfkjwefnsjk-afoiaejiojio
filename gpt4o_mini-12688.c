//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_TESTS 10
#define SLEEP_INTERVAL 1

volatile sig_atomic_t keep_running = 1;

void handle_signal(int signal) {
    keep_running = 0;
}

void print_metrics(float latency, float packet_loss) {
    printf("\n--- Network QoS Metrics ---\n");
    printf("Current Latency: %.2f ms\n", latency);
    printf("Packet Loss: %.2f%%\n", packet_loss);
    printf("----------------------------\n");
}

float simulate_latency() {
    return (float)(rand() % 100) / 10; // Random latency between 0.0 ms and 10.0 ms
}

float simulate_packet_loss() {
    return (float)(rand() % 100); // Random packet loss percentage from 0% to 99%
}

void monitor_qos() {
    float total_latency = 0;
    float total_packet_loss = 0;

    for (int i = 0; i < NUM_TESTS; i++) {
        if (!keep_running) break;

        float latency = simulate_latency();
        float packet_loss = simulate_packet_loss();

        total_latency += latency;
        total_packet_loss += packet_loss;

        print_metrics(latency, packet_loss);
        sleep(SLEEP_INTERVAL);
    }

    float avg_latency = total_latency / NUM_TESTS;
    float avg_packet_loss = total_packet_loss / NUM_TESTS;

    printf("\n--- Average Network QoS Metrics ---\n");
    printf("Average Latency: %.2f ms\n", avg_latency);
    printf("Average Packet Loss: %.2f%%\n", avg_packet_loss);
    printf("------------------------------------\n");
}

int main() {
    signal(SIGINT, handle_signal); // Capture Ctrl+C to gracefully exit

    printf("Starting Network Quality of Service (QoS) Monitor...\n");
    printf("Press Ctrl+C to stop the monitoring...\n");

    monitor_qos();

    printf("Monitoring stopped. Exiting program.\n");
    return 0;
}