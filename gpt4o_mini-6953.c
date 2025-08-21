//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#define PING_COMMAND "ping -c 4 google.com"
#define BUFFER_SIZE 128

typedef struct {
    float loss_percentage;
    float avg_latency_ms;
} NetworkStatus;

void parse_ping_output(const char *ping_output, NetworkStatus *status) {
    char *line;
    const char delimiter[2] = "\n";
    line = strtok(ping_output, delimiter);

    while (line != NULL) {
        if (strstr(line, "packet loss") != NULL) {
            sscanf(line, " %*d packets transmitted, %f%% packet loss", &status->loss_percentage);
        }
        if (strstr(line, "average") != NULL) {
            sscanf(line, " rtt min/avg/max/mdev = %*f/%f/%*f/%*f ms", &status->avg_latency_ms);
        }
        line = strtok(NULL, delimiter);
    }
}

void monitor_network() {
    NetworkStatus status;
    char ping_output[BUFFER_SIZE * 4]; // Buffering multiple lines
    FILE *fp;

    while (1) {
        memset(ping_output, 0, sizeof(ping_output));
        fp = popen(PING_COMMAND, "r");
        if (fp == NULL) {
            fprintf(stderr, "Failed to run command\n");
            exit(1);
        }

        // Read the output a line at a time
        char buffer[BUFFER_SIZE];
        while (fgets(buffer, sizeof(buffer)-1, fp) != NULL) {
            strncat(ping_output, buffer, sizeof(ping_output)-strlen(ping_output)-1);
        }
        pclose(fp);

        // Parse output
        parse_ping_output(ping_output, &status);

        // Display results
        printf("\n----- Network Status -----\n");
        printf("Packet Loss: %.2f%%\n", status.loss_percentage);
        printf("Average Latency: %.2f ms\n", status.avg_latency_ms);
        if (status.loss_percentage > 0) {
            printf("Warning: Packet loss detected!\n");
        }
        if (status.avg_latency_ms > 100) {
            printf("Warning: High latency detected!\n");
        }
        printf("--------------------------\n");
        
        sleep(5); // Check every 5 seconds
    }
}

int main() {
    printf("Starting Network QoS Monitor...\n");
    monitor_network();
    return 0;
}