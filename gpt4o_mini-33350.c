//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char signalLevel[6];
} Network;

void parseNetworkLine(char *line, Network *network) {
    char *ssid_start = strstr(line, "ESSID:\"");
    if (ssid_start) {
        ssid_start += 7; // Move pointer past "ESSID:\""
        char *ssid_end = strstr(ssid_start, "\"");
        if (ssid_end) {
            size_t ssid_length = ssid_end - ssid_start;
            strncpy(network->ssid, ssid_start, ssid_length);
            network->ssid[ssid_length] = '\0';
        }
    }

    char *signal_start = strstr(line, "Signal level=");
    if (signal_start) {
        signal_start += 13; // Move pointer past "Signal level="
        char *signal_end = strstr(signal_start, " ");
        if (signal_end) {
            size_t signal_length = signal_end - signal_start;
            strncpy(network->signalLevel, signal_start, signal_length);
            network->signalLevel[signal_length] = '\0';
        }
    }
}

int main() {
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    Network networks[MAX_NETWORKS];
    int networkCount = 0;

    // Run the iwlist command to scan for networks
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        return 1;
    }

    // Read and parse the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            if (networkCount < MAX_NETWORKS) {
                parseNetworkLine(buffer, &networks[networkCount]);
                networkCount++;
            }
        }
    }

    // Close the command stream
    pclose(fp);

    // Display the results
    printf("Found %d networks:\n", networkCount);
    printf("%-32s %s\n", "SSID", "Signal Level");
    printf("%-32s %s\n", "----", "------------");

    for (int i = 0; i < networkCount; i++) {
        printf("%-32s %s dBm\n", networks[i].ssid, networks[i].signalLevel);
    }

    return 0;
}