//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define TARGET_IP "8.8.8.8"
#define PING_COUNT 10
#define REPORT_INTERVAL 1

void handle_sigint(int sig) {
    printf("\n\nGracefully shutting down the QoS monitor. Thank you for using it!\n");
    exit(0);
}

void ping_target() {
    char command[100];
    snprintf(command, sizeof(command), "ping -c %d %s | tail -n 10", PING_COUNT, TARGET_IP);
    system(command);
}

void calculate_throughput() {
    printf("\nCalculating throughput...\n");
    
    // Simulated throughput calculation
    int data_sent = 1024 * 100; // 100 KB sent
    sleep(1); // Simulated delay
    int data_received = data_sent - (data_sent * 0.05); // Simulated 5% packet loss

    double throughput = data_received / 1024.0; // Convert to KB
    printf("Throughput: %.2f KB/s\n", throughput);
}

void report_quality() {
    printf("\n--- Network Quality Report ---\n");
    int success = 0, failure = 0;

    // Pinging target for quality assessment
    for (int i = 0; i < PING_COUNT; i++) {
        FILE *fp;
        char buffer[128];
        int status;

        // Ping command
        snprintf(buffer, sizeof(buffer), "ping -c 1 -W 1 %s", TARGET_IP);
        if ((fp = popen(buffer, "r")) == NULL) {
            perror("popen failed");
            continue;
        }

        // Parse output
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            if (strstr(buffer, "1 received")) {
                success++;
            } else {
                failure++;
            }
        }

        status = pclose(fp);
        if (status == -1) {
            perror("pclose failed");
        }

        sleep(REPORT_INTERVAL);
    }

    // Summary
    printf("Ping success: %d, Ping failure: %d\n", success, failure);
    printf("Overall packet loss: %.2f%%\n", (double)failure / PING_COUNT * 100);
}

int main() {
    // Setup signal handler for graceful shutdown
    signal(SIGINT, handle_sigint);

    printf("Welcome to the Network Quality of Service Monitor!\n");
    printf("Monitoring target: %s\n", TARGET_IP);
    
    while (1) {
        ping_target();
        report_quality();
        calculate_throughput();
        printf("\nPress Ctrl+C to stop monitoring.\n");
        sleep(5); // Delay before the next report
    }

    return 0;
}