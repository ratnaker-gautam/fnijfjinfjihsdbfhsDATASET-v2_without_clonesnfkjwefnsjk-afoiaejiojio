//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char ssid[MAX_NAME_LENGTH];
    int signal_level;
} WirelessNetwork;

void scan_networks(WirelessNetwork networks[], int *count) {
    FILE *fp;
    char path[1035];
    
    // Execute the command to scan for available wireless networks
    fp = popen("iwlist wlan0 scan | grep 'ESSID\\|Signal'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    char current_ssid[MAX_NAME_LENGTH] = "";
    int current_signal = 0;
    int network_index = 0;

    // Read the output a line at a time - output it.
    while (fgets(path, sizeof(path) - 1, fp) != NULL) {
        if (strstr(path, "ESSID")) {
            sscanf(path, " ESSID:\"%[^\"]\"", current_ssid);
        } else if (strstr(path, "Signal")) {
            sscanf(path, " Signal level=%d", &current_signal);
            if (network_index < MAX_NETWORKS) {
                strncpy(networks[network_index].ssid, current_ssid, MAX_NAME_LENGTH);
                networks[network_index].signal_level = current_signal;
                network_index++;
            }
        }
    }
    *count = network_index;
    pclose(fp);
}

void print_networks(const WirelessNetwork networks[], int count) {
    printf("%-40s %s\n", "SSID", "Signal Level (dBm)");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-40s %d dBm\n", networks[i].ssid, networks[i].signal_level);
    }
}

void sort_networks(WirelessNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_level < networks[j + 1].signal_level) {
                WirelessNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("Wireless Network Scanner\n");
    printf("--------------------------\n");

    scan_networks(networks, &count);
    sort_networks(networks, count);
    print_networks(networks, count);
    
    return 0;
}