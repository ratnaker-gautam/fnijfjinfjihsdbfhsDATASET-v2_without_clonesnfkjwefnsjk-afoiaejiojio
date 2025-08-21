//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char signal_level[32];
    char encryption[32];
} Network;

void parse_network_info(const char *buffer, Network *networks, int *network_count) {
    char *line = strtok((char *)buffer, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        } else if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%s", networks[*network_count].signal_level);
        } else if (strstr(line, "Encryption key:") != NULL) {
            sscanf(line, " Encryption key:%s", networks[*network_count].encryption);
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void scan_wireless_networks(Network *networks, int *network_count) {
    FILE *fp;
    char command[MAX_BUFFER];
    char buffer[MAX_BUFFER * MAX_NETWORKS];

    // Execute the iwlist command to get wireless information
    snprintf(command, sizeof(command), "sudo iwlist wlan0 scanning 2>/dev/null");
    fp = popen(command, "r");

    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(1);
    }

    // Read the output a line at a time - output it.
    fread(buffer, sizeof(char), sizeof(buffer), fp);
    parse_network_info(buffer, networks, network_count);

    // Close the process
    pclose(fp);
}

void display_networks(Network *networks, int network_count) {
    printf("Found Networks:\n");
    printf("%-30s %-15s %-10s\n", "SSID", "Signal Level", "Encryption");
    printf("%-30s %-15s %-10s\n", "------------------------------", "---------------", "----------");

    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-15s %-10s\n", networks[i].ssid, 
                                          networks[i].signal_level, 
                                          networks[i].encryption);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Scan wireless networks
    scan_wireless_networks(networks, &network_count);

    // Display the found networks
    display_networks(networks, network_count);

    return 0;
}