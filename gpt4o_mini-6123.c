//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 2048
#define MAX_NETWORKS 100
#define SSID_SIZE 33

typedef struct {
    char ssid[SSID_SIZE];
    char signal_level[20];
    char frequency[20];
} WirelessNetwork;

void parse_line(char *line, WirelessNetwork *network, int index) {
    if (strstr(line, "ESSID:")) {
        sscanf(line, " ESSID:\"%[^\"]\"", network[index].ssid);
    }
    if (strstr(line, "Signal level=")) {
        sscanf(line, " Signal level=%s", network[index].signal_level);
    }
    if (strstr(line, "Frequency:")) {
        sscanf(line, " Frequency:%s", network[index].frequency);
    }
}

void scan_networks() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Using iwlist command to get the wireless networks
    fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(1);
    }

    // Read the output from iwlist command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (network_count >= MAX_NETWORKS) break;

        // Check if the line is related to a wireless network
        if (strstr(buffer, "Cell ")) {
            parse_line(buffer, networks, network_count);
            network_count++;
        } else {
            parse_line(buffer, networks, network_count - 1);
        }
    }

    // Close the command stream
    pclose(fp);

    // Output the detected networks
    printf("\nDetected Wireless Networks:\n");
    printf("--------------------------------------\n");
    printf("%-30s %-20s %-15s\n", "SSID", "Signal Level", "Frequency");
    printf("--------------------------------------\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20s %-15s\n", networks[i].ssid, networks[i].signal_level, networks[i].frequency);
    }
}

int main() {
    // Run the wireless network scan
    scan_networks();
    return 0;
}