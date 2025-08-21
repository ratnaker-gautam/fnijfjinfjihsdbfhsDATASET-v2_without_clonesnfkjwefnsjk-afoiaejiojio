//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <errno.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32
#define BUFFER_SIZE 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_level;
} WirelessNetwork;

void print_networks(WirelessNetwork networks[], int count) {
    printf("Available Wireless Networks:\n");
    printf("%-32s %-12s\n", "SSID", "Signal Level");
    printf("----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-12d dBm\n", networks[i].ssid, networks[i].signal_level);
    }
}

int fetch_network_info(WirelessNetwork networks[]) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;
    
    // Using 'iwlist' command to scan wireless networks
    fp = popen("sudo iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *ssid_ptr = strstr(buffer, "ESSID:");
        if (ssid_ptr) {
            ssid_ptr += 7; // Move past "ESSID: " 
            char *end_quote = strchr(ssid_ptr, '\"');
            if (end_quote) {
                *end_quote = '\0';
                strncpy(networks[count].ssid, ssid_ptr, SSID_LENGTH);
                networks[count].signal_level = -1; // Initialize signal level as unknown

                // Attempting to capture the signal level from subsequent lines
                fgets(buffer, sizeof(buffer), fp); // Assume next line contains 'Signal level'
                char *signal_ptr = strstr(buffer, "Signal level=");
                if (signal_ptr) {
                    sscanf(signal_ptr, "Signal level=%d", &networks[count].signal_level);
                }

                count++;
                if (count >= MAX_NETWORKS) break;
            }
        }
    }

    pclose(fp);
    return count;
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = fetch_network_info(networks);

    if (network_count < 0) {
        fprintf(stderr, "Error fetching network information.\n");
        return EXIT_FAILURE;
    }

    print_networks(networks, network_count);
    return EXIT_SUCCESS;
}