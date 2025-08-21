//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[32];
    char address[18];
    int signal_strength;
    int channel;
} WiFiNetwork;

void parse_network_info(const char *info, WiFiNetwork *network) {
    // Example info line: "Address: xx:xx:xx:xx:xx:xx Channel: 6 Signal level=-45 dBm"
    sscanf(info, "Address: %17s Channel: %d Signal level=%d dBm", network->address, &network->channel, &network->signal_strength);
    
    // Retrieve SSID from the next line, usually
    if (sscanf(info, "%*[^:]: \"%31[^\"]\"", network->ssid) == 1) {
        // Successfully extracted SSID
    }
}

void list_wifi_networks() {
    FILE *fp;
    char path[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Run the iwlist command to get the wireless network info
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    // Read the output line by line
    while (fgets(path, sizeof(path), fp) != NULL) {
        if (strstr(path, "Cell") != NULL) {
            // New network found
            if (network_count < MAX_NETWORKS) {
                parse_network_info(path, &networks[network_count]);
                network_count++;
            }
        }
    }

    // Close the pipe
    pclose(fp);

    // Display the results
    printf("%-32s %-18s %-10s %-10s\n", "SSID", "MAC Address", "Channel", "Signal Strength");
    printf("%-32s %-18s %-10s %-10s\n", "----", "-----------", "-------", "----------------");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-18s %-10d %-10d dBm\n", 
            networks[i].ssid, 
            networks[i].address, 
            networks[i].channel, 
            networks[i].signal_strength);
    }
}

int main() {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("==============================\n");
    list_wifi_networks();
    return 0;
}