//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_DELIMITER_LENGTH 10

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char signal_level[10];
    char quality[10];
} WirelessNetwork;

void clear_network(WirelessNetwork *network) {
    memset(network->ssid, 0, MAX_SSID_LENGTH);
    memset(network->signal_level, 0, 10);
    memset(network->quality, 0, 10);
}

void scan_networks(WirelessNetwork networks[], int *network_count) {
    FILE *fp;
    char path[1035];
    
    // Open the command for reading.
    fp = popen("sudo iwlist wlan0 scan", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    *network_count = 0;
    while (fgets(path, sizeof(path) - 1, fp) != NULL) {
        if (*network_count >= MAX_NETWORKS) {
            printf("Maximum network limit reached.\n");
            break;
        }

        if (strstr(path, "ESSID:")) {
            WirelessNetwork network;
            clear_network(&network);
            
            sscanf(path, " ESSID:\"%[^\"]\"", network.ssid);
            fgets(path, sizeof(path) - 1, fp); // Move to next line

            // Extract signal level
            if (strstr(path, "Signal level=")) {
                sscanf(path, " Signal level=%s", network.signal_level);
            }

            fgets(path, sizeof(path) - 1, fp); // Move to next line

            // Extract quality
            if (strstr(path, "Quality=")) {
                sscanf(path, " Quality=%s", network.quality);
            }

            networks[*network_count] = network;
            (*network_count)++;
        }
    }

    pclose(fp);
}

void display_networks(const WirelessNetwork networks[], int network_count) {
    printf("Found %d networks:\n", network_count);
    printf("%-32s %-15s %-15s\n", "SSID", "Signal Level", "Quality");
    printf("%-32s %-15s %-15s\n", "----", "------------", "-------");

    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-15s %-15s\n", networks[i].ssid, networks[i].signal_level, networks[i].quality);
    }
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}