//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_LEVEL 10

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_level;
} Network;

void parse_output(char *line, Network *network, int *count) {
    char *ssid_start = strstr(line, "ESSID:\"");
    char *signal_start = strstr(line, "Signal level=");

    if (ssid_start && signal_start) {
        // Extract SSID
        ssid_start += strlen("ESSID:\"");
        char *ssid_end = strstr(ssid_start, "\"");
        if (ssid_end) {
            *ssid_end = '\0';
            strncpy(network[*count].ssid, ssid_start, MAX_SSID_LENGTH - 1);
            network[*count].ssid[MAX_SSID_LENGTH - 1] = '\0';

            // Extract signal level
            signal_start += strlen("Signal level=");
            network[*count].signal_level = atoi(signal_start);

            (*count)++;
        }
    }
}

void scan_networks(Network *networks, int *network_count) {
    FILE *fp;
    char buffer[256];
    fp = popen("iwlist scan", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        exit(1);
    }

    *network_count = 0;
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        parse_output(buffer, networks, network_count);
        if (*network_count >= MAX_NETWORKS) {
            break; // Prevent overflow
        }
    }

    pclose(fp);
}

void display_networks(Network *networks, int network_count) {
    printf("Found %d networks:\n", network_count);
    printf("%-30s %-15s\n", "SSID", "Signal Level (dBm)");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-15d\n", networks[i].ssid, networks[i].signal_level);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);
    display_networks(networks, network_count);
    
    return 0;
}