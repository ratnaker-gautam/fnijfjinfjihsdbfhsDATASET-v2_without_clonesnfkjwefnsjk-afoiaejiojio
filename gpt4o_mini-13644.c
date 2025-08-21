//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SSID_LENGTH 32
#define MAX_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} Network;

void print_networks(Network networks[], int count) {
    printf("\nWi-Fi Networks Found:\n");
    printf("%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int scan_wifi(Network networks[]) {
    FILE *fp;
    char buffer[256];
    int count = 0;

    // Run the `iwlist` command to scan for available networks
    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            // Extract SSID
            char *ssid_start = strchr(buffer, '\"') + 1;
            char *ssid_end = strchr(ssid_start, '\"');
            if (ssid_end) {
                *ssid_end = '\0';
                strcpy(networks[count].ssid, ssid_start);
            }
        }
        
        if (strstr(buffer, "Signal level=") != NULL) {
            // Extract Signal Strength
            int signal_strength;
            sscanf(buffer, " Signal level=%d", &signal_strength);
            networks[count].signal_strength = signal_strength;
            count++;
        }
        if (count >= MAX_NETWORKS) break;  // Limit to maximum allowed networks
    }
    pclose(fp);

    return count;
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("--------------------------------\n");
    
    while (1) {
        network_count = scan_wifi(networks);
        if (network_count < 0) {
            fprintf(stderr, "Error scanning Wi-Fi networks.\n");
            return 1;
        } else if (network_count == 0) {
            printf("No Wi-Fi networks found.\n");
        } else {
            print_networks(networks, network_count);
        }

        // Wait for 10 seconds before scanning again
        printf("\nScanning again in 10 seconds...\n");
        sleep(10);
    }

    return 0;
}