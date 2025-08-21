//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[128];
    int signal_strength;
} WiFiNetwork;

void parse_networks(const char *buffer, WiFiNetwork networks[], int *count) {
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (line[0] == 'S') { // Look for lines starting with 'S' for SSID
            sscanf(line, "SSID: %127s SignalStrength: %d", networks[*count].ssid, &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void print_networks(const WiFiNetwork networks[], int count) {
    printf("Available Wireless Networks:\n");
    printf("%-30s | Signal Strength\n", "SSID");
    printf("--------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s | %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void scan_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Use the 'iwlist' command to scan for available networks
    fp = popen("iwlist wlan0 scan | grep -E 'ESSID|Signal Level'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        exit(1);
    }

    // Read the output a line at a time
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (*count >= MAX_NETWORKS) {
            break; // Avoid overflow
        }
        parse_networks(buffer, networks, count);
    }

    pclose(fp);
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("🔍 Scanning for Wireless Networks... Please wait.\n");
    scan_networks(networks, &count);

    if (count > 0) {
        print_networks(networks, count);
    } else {
        printf("No wireless networks found.\n");
    }

    return 0;
}