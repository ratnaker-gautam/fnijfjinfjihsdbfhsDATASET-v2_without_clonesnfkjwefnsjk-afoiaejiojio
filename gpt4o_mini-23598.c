//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_BUFFER_SIZE 256

typedef struct {
    char ssid[50];
    char mac_address[18];
    int signal_strength;
} Network;

void parse_scan_results(const char *scan_output, Network networks[], int *network_count) {
    char *line = strtok(scan_output, "\n");
    *network_count = 0;

    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            // Extract SSID
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        } else if (strstr(line, "Address:") != NULL) {
            // Extract MAC Address
            sscanf(line, " Address: %s", networks[*network_count].mac_address);
        } else if (strstr(line, "Signal level=") != NULL) {
            // Extract Signal Strength
            sscanf(line, " Signal level=%d", &networks[*network_count].signal_strength);
            
            // Increment the network count after full information is gathered
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(const Network networks[], int network_count) {
    printf("Found Wireless Networks:\n");
    printf("%-30s %-20s %-15s\n", "Network Name (SSID)", "MAC Address", "Signal Strength");
    printf("-----------------------------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20s %-15d dBm\n", networks[i].ssid, networks[i].mac_address, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;
    char command[COMMAND_BUFFER_SIZE];
    char scan_output[4096];
    FILE *fp;

    // Prepare the command to scan for wireless networks
    snprintf(command, sizeof(command), "iwlist scan");

    // Execute the command and read its output
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return 1;
    }

    // Read all output from the command
    fread(scan_output, sizeof(char), sizeof(scan_output), fp);
    pclose(fp);

    // Parse the scan results and store in networks array
    parse_scan_results(scan_output, networks, &network_count);

    // Display the scanned networks
    display_networks(networks, network_count);

    return 0;
}