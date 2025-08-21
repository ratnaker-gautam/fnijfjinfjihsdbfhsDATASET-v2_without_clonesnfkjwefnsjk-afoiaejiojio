//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_BUFFER 256
#define PING_COUNT 4

void check_network_quality(const char *host) {
    char command[MAX_BUFFER];
    snprintf(command, sizeof(command), "ping -c %d %s", PING_COUNT, host);
    
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run ping command");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER];
    int packet_loss = 0;
    double rtt_sum = 0.0;
    double avg_rtt = 0.0;

    // Read ping output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "loss") != NULL) {
            sscanf(buffer, "%*s %*s %d%%", &packet_loss);
        }
        if (strstr(buffer, "avg") != NULL) {
            sscanf(buffer, "rtt min/avg/max/mdev = %*f/%lf/%*f/%*f ms", &avg_rtt);
        }
    }

    pclose(fp);

    // Determine status based on packet loss and latency
    printf("\nNetwork Quality Status:\n");
    if (packet_loss == 0 && avg_rtt < 50) {
        printf("Excellent: 0%% packet loss, Avg RTT: %.2f ms\n", avg_rtt);
    } else if (packet_loss <= 5 && avg_rtt < 100) {
        printf("Good: %d%% packet loss, Avg RTT: %.2f ms\n", packet_loss, avg_rtt);
    } else if (packet_loss <= 10 || avg_rtt < 200) {
        printf("Fair: %d%% packet loss, Avg RTT: %.2f ms\n", packet_loss, avg_rtt);
    } else {
        printf("Poor: %d%% packet loss, Avg RTT: %.2f ms\n", packet_loss, avg_rtt);
    }
}

void shape_shifting_style() {
    const char *hosts[] = {
        "8.8.8.8", // Google DNS
        "1.1.1.1", // Cloudflare DNS
        "github.com", // GitHub
        "example.com" // Example domain
    };
    
    const int num_hosts = sizeof(hosts) / sizeof(hosts[0]);
    int interval = 5;

    printf("Starting Network Quality Monitoring...\n");
    while (1) {
        for (int i = 0; i < num_hosts; i++) {
            printf("\nMonitoring host: %s\n", hosts[i]);
            check_network_quality(hosts[i]);

            // Sleep before checking next host
            sleep(interval);
        }
    }
}

int main() {
    shape_shifting_style();
    return 0;
}