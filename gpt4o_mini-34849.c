//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[33];
    char mac_address[18];
    int signal_strength;
} Network;

void parse_networks(char *output, Network networks[], int *network_count) {
    char *line = strtok(output, "\n");
    while (line != NULL) {
        // Example line: "Cell 01 - Address: 00:14:22:01:23:45"
        if (strstr(line, "Address:") != NULL) {
            sscanf(line, "Cell %*d - Address: %s", networks[*network_count].mac_address);
        }

        // Example line: "ESSID:\"myNetwork\""
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        }

        // Example line: "Quality=50/100  Signal level=-50 dBm"
        if (strstr(line, "Quality=") != NULL) {
            sscanf(line, " Quality=%*d/%*d  Signal level=%d", &networks[*network_count].signal_strength);
            (*network_count)++;
        }

        line = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int network_count) {
    printf("Detected Wireless Networks:\n");
    printf("===========================\n");
    printf("%-20s %-20s %s\n", "SSID", "MAC Address", "Signal Strength (dBm)");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-20s %-20s %d\n", networks[i].ssid, networks[i].mac_address, networks[i].signal_strength);
    }
}

int main() {
    char command[BUFFER_SIZE];
    char output[BUFFER_SIZE * MAX_NETWORKS];
    FILE *fp;
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Run iwlist command to scan for wireless networks
    snprintf(command, sizeof(command), "sudo iwlist wlan0 scan 2>/dev/null");

    // Execute command and read output
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read output of the command
    fread(output, 1, sizeof(output), fp);
    pclose(fp);

    // Parse networks from output
    parse_networks(output, networks, &network_count);

    // Display the networks found
    display_networks(networks, network_count);

    return 0;
}