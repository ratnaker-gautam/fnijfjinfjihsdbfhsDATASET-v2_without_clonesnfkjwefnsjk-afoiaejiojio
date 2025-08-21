//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char mac[18];
    int signal_strength; // signal strength in dBm
    int frequency; // frequency in MHz
} NetworkInfo;

void parse_network_info(const char *buffer, NetworkInfo *network) {
    char *ssid_start, *ssid_end;
    char *mac_start, *mac_end;
    char *signal_start, *frequency_start;

    // Extract SSID
    ssid_start = strstr(buffer, "ESSID:");
    if (ssid_start) {
        ssid_start += 6; // Move past "ESSID:"
        ssid_end = strchr(ssid_start, '\"');
        if (ssid_end) {
            strncpy(network->ssid, ssid_start + 1, ssid_end - ssid_start - 1);
            network->ssid[ssid_end - ssid_start - 1] = '\0'; // Null terminate
        }
    }

    // Extract MAC address
    mac_start = strstr(buffer, "Address:");
    if (mac_start) {
        mac_start += 9; // Move past "Address:"
        strncpy(network->mac, mac_start, 17);
        network->mac[17] = '\0'; // Null terminate
    }

    // Extract signal strength
    signal_start = strstr(buffer, "Signal level=");
    if (signal_start) {
        sscanf(signal_start, "Signal level=%d", &network->signal_strength);
    }

    // Extract frequency
    frequency_start = strstr(buffer, "Frequency:");
    if (frequency_start) {
        sscanf(frequency_start, "Frequency:%d", &network->frequency);
    }
}

void scan_networks(NetworkInfo *networks, int *network_count) {
    FILE *fp;
    char command[MAX_BUFFER];
    char buffer[MAX_BUFFER];

    snprintf(command, sizeof(command), "iwlist wlan0 scan");
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *network_count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell")) {
            if (*network_count < MAX_NETWORKS) {
                parse_network_info(buffer, &networks[*network_count]);
                (*network_count)++;
            }
        }
    }

    pclose(fp);
}

void display_networks(const NetworkInfo *networks, int network_count) {
    printf("Found %d networks:\n", network_count);
    printf("%-20s %-17s %-15s %-10s\n", "SSID", "MAC Address", "Signal Strength", "Frequency");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-20s %-17s %-15d dBm %-10d MHz\n",
               networks[i].ssid,
               networks[i].mac,
               networks[i].signal_strength,
               networks[i].frequency);
    }
}

int main() {
    NetworkInfo networks[MAX_NETWORKS];
    int network_count = 0;

    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}