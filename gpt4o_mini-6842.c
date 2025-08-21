//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_SCAN_OUTPUT 1024

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int quality;
    int frequency;
} WirelessNetwork;

void parse_scan_output(char *output, WirelessNetwork *networks, int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL && *count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        }
        if (strstr(line, "Quality=") != NULL) {
            sscanf(line, " Quality=%d", &networks[*count].quality);
        }
        if (strstr(line, "Frequency:") != NULL) {
            sscanf(line, " Frequency:%d", &networks[*count].frequency);
        }

        // Only increment the count if all three pieces of info are available
        if (strlen(networks[*count].ssid) > 0 && networks[*count].quality > 0) {
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void scan_wifi_networks() {
    FILE *fp;
    char path[MAX_SCAN_OUTPUT];
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Execute the command to scan for networks
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time and store it in a string
    while (fgets(path, sizeof(path), fp) != NULL) {
        parse_scan_output(path, networks, &network_count);
    }

    // Close the command
    pclose(fp);

    // Display the results
    printf("Discovered Wireless Networks:\n");
    printf("%-30s %-10s %-12s\n", "SSID", "Quality", "Frequency (MHz)");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-10d %-12d\n", networks[i].ssid, networks[i].quality, networks[i].frequency);
    }
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("-------------------------\n");
    scan_wifi_networks();
    return 0;
}