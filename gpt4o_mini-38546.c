//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_LINE_LENGTH 256

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength; // In dBm
} WiFiNetwork;

void parseLine(const char *line, WiFiNetwork *network) {
    // Check if the line contains signal level
    if (strstr(line, "ESSID:") != NULL) {
        sscanf(line, " ESSID:\"%[^\"]\"", network->ssid);
    } else if (strstr(line, "Signal level=") != NULL) {
        sscanf(line, " Signal level=%d", &network->signal_strength);
    }
}

void displayNetworks(WiFiNetwork *networks, int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("==============================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    FILE *fp;
    char command[] = "sudo iwlist scan";
    char line[MAX_LINE_LENGTH];
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Execute the command and open a pipe to read results
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        return 1;
    }

    // Read command output a line at a time
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (network_count >= MAX_NETWORKS) {
            break; // Prevent overflow
        }
        
        if (strstr(line, "Cell") != NULL) {
            // New Wi-Fi network found, prepare to store its details
            parseLine(line, &networks[network_count]);
        } else {
            parseLine(line, &networks[network_count]);
            if (line[0] == '\n') { // End of current network details
                network_count++;
            }
        }
    }

    // Close the pipe
    pclose(fp);

    // Display gathered networks
    displayNetworks(networks, network_count);

    return 0;
}