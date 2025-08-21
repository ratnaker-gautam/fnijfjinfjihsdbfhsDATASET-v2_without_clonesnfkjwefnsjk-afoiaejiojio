//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PING_COUNT 10
#define BUFFER_SIZE 256

void checkLatency(const char *host) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "ping -c %d %s", PING_COUNT, host);
    
    printf("\nChecking Latency to %s...\n", host);
    int ret = system(command);
    if (ret == -1) {
        printf("Failed to execute ping command.\n");
    }
}

void checkThroughput(const char *host) {
    printf("\nChecking Throughput to %s...\n", host);
    char command[BUFFER_SIZE];
    
    // Start a simple iperf server in a separate process
    if (fork() == 0) {
        char *server_args[] = {"iperf", "-s", NULL};
        execvp("iperf", server_args);
        exit(1); // Should not reach here unless exec failed
    }

    sleep(2); // Give the server time to start

    snprintf(command, sizeof(command), "iperf -c %s -t 10", host);
    
    int ret = system(command);
    if (ret == -1) {
        printf("Failed to execute iperf command.\n");
    }

    // Clean up the iperf server
    // You can find the actual implementation to terminate the server properly if necessary
}

void checkPacketLoss(const char *host) {
    printf("\nChecking Packet Loss to %s...\n", host);
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "ping -c %d %s | grep 'packet loss'", PING_COUNT, host);
    
    int ret = system(command);
    if (ret == -1) {
        printf("Failed to execute packet loss command.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname/IP>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *host = argv[1];

    printf("Network Quality of Service Monitor\n");
    printf("Monitoring network quality metrics for: %s\n", host);

    checkLatency(host);
    checkPacketLoss(host);
    checkThroughput(host);

    printf("\nMonitoring Complete.\n");
    return EXIT_SUCCESS;
}