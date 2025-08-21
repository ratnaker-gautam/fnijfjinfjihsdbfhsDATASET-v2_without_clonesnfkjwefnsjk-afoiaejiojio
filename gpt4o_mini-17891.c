//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    char signal_level[32];
    char frequency[32];
} Network;

void scan_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // Run the iwlist command to scan for networks
    fp = popen("sudo iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }
    
    int network_index = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            // Extract ESSID
            sscanf(buffer, "  ESSID:\"%[^\"]\"", networks[network_index].ssid);
        }
        if (strstr(buffer, "Signal level=") != NULL) {
            // Extract Signal Level
            sscanf(buffer, "  Signal level=%s", networks[network_index].signal_level);
        }
        if (strstr(buffer, "Frequency:") != NULL) {
            // Extract Frequency
            sscanf(buffer, "  Frequency: %s", networks[network_index].frequency);
            
            // Increment the network index now that we have all details
            network_index++;
            if (network_index >= MAX_NETWORKS) break;
        }
    }
    
    *count = network_index; // Set the count of networks found
    pclose(fp);
}

void print_networks(Network networks[], int count) {
    printf("\nAvailable Wireless Networks:\n");
    printf("%-30s %-20s %-15s\n", "SSID", "Signal Level", "Frequency");
    printf("-----------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s %-20s %-15s\n", networks[i].ssid, networks[i].signal_level, networks[i].frequency);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;
    
    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);
    
    if (network_count > 0) {
        print_networks(networks, network_count);
    } else {
        printf("No wireless networks found.\n");
    }
    
    return 0;
}