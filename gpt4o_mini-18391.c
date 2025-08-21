//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 16

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_level;
} Network;

void print_networks(Network networks[], int count) {
    printf("\n%-32s %-16s\n", "SSID", "Signal Level (dBm)");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-16d\n", networks[i].ssid, networks[i].signal_level);
    }
}

void scan_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[256];
    *count = 0;

    // Execute the iwlist command to get the list of networks
    fp = popen("iwlist wlan0 scan | grep 'ESSID\\|Signal level'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        exit(1);
    }

    char ssid[MAX_SSID_LEN];
    int signal_level = 0;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check for ESSID and signal level
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", ssid); // Extract the SSID
        } else if (strstr(buffer, "Signal level=") != NULL) {
            sscanf(buffer, " Signal level=%d", &signal_level); // Extract the signal level
            // Store in the network array if it doesn't exceed max
            if (*count < MAX_NETWORKS) {
                strcpy(networks[*count].ssid, ssid);
                networks[*count].signal_level = signal_level;
                (*count)++;
            }
        }
    }

    pclose(fp);
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    // Scan for networks
    scan_networks(networks, &network_count);

    // Print scanned networks
    print_networks(networks, network_count);

    return 0;
}