//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[33];
    char encryption[20];
    int signal_strength;
} Network;

void fetch_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // Clear previous network data
    *count = 0;

    // Execute "iwlist scanning" command to fetch the data
    fp = popen("iwlist scan 2>/dev/null | grep -E 'ESSID|Quality|Encryption'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening pipe!\n");
        exit(EXIT_FAILURE);
    }

    int network_index = -1;

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        // Parse the fetched results
        if (strstr(buffer, "ESSID:")) {
            network_index++;
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[network_index].ssid);
        } else if (strstr(buffer, "Quality")) {
            sscanf(buffer, " Quality=%d", &networks[network_index].signal_strength);
            networks[network_index].signal_strength = networks[network_index].signal_strength / 2; // convert quality to dBm
        } else if (strstr(buffer, "Encryption")) {
            if (strstr(buffer, "off")) {
                strcpy(networks[network_index].encryption, "Open");
            } else {
                strcpy(networks[network_index].encryption, "Protected");
            }
        }
    }
    
    *count = network_index + 1; // Total networks found
    pclose(fp);
}

void print_networks(Network networks[], int count) {
    printf("\n**** Wireless Networks Found ****\n");
    printf("%-32s %-15s %-15s\n", "SSID", "Encryption", "Signal (dBm)");
    printf("%-32s %-15s %-15s\n", "--------------------------------", "---------------", "----------------");
    
    for (int i = 0; i < count; ++i) {
        printf("%-32s %-15s %-15d\n", networks[i].ssid, networks[i].encryption, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int count;

    // Fetch and print the wireless networks
    fetch_networks(networks, &count);
    
    if (count == 0) {
        printf("No wireless networks found.\n");
    } else {
        print_networks(networks, count);
    }

    // Add a surprise feature: Continuously scan networks every 5 seconds!
    while (1) {
        printf("\n--- Rescanning in 5 seconds... ---\n");
        sleep(5);
        fetch_networks(networks, &count);
        print_networks(networks, count);
    }

    return 0;
}