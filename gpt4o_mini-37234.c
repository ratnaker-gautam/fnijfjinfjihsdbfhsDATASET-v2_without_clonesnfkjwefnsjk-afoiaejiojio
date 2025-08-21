//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 512

typedef struct {
    char ssid[32];
    char mac_address[18];
    char signal_quality[8];
    int frequency;
} WirelessNetwork;

void parse_wireless_info(char *line, WirelessNetwork *network) {
    if (strstr(line, "ESSID:")) {
        sscanf(line, " ESSID:\"%[^\"]\"", network->ssid);
    } 
    else if (strstr(line, "Address:")) {
        sscanf(line, " Address: %17s", network->mac_address);
    } 
    else if (strstr(line, "Quality=")) {
        sscanf(line, " Quality=%7[^/]/%*s", network->signal_quality);
    } 
    else if (strstr(line, "Frequency:")) {
        sscanf(line, " Frequency:%d", &network->frequency);
    }
}

void display_networks(WirelessNetwork networks[], int count) {
    printf("\n%20s %20s %15s %10s\n", "SSID", "MAC Address", "Signal Quality", "Frequency");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%20s %20s %15s %10d MHz\n", 
            networks[i].ssid, 
            networks[i].mac_address, 
            networks[i].signal_quality, 
            networks[i].frequency);
    }
}

int scan_networks(WirelessNetwork networks[]) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    // Execute the iwlist command
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Look for new network and initialize a new entry in the structure
        if (strstr(buffer, "Cell")) {
            if (count >= MAX_NETWORKS) break; // Prevent overflow
            memset(&networks[count], 0, sizeof(WirelessNetwork));
            count++;
        }
        // Parse the info for each network
        parse_wireless_info(buffer, &networks[count - 1]);
    }

    // Close the command stream
    pclose(fp);
    return count;
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int found_networks;

    printf("Wireless Network Scanner\n");
    printf("=========================\n");

    found_networks = scan_networks(networks);
    if (found_networks > 0) {
        display_networks(networks, found_networks);
    } else {
        printf("No networks found or an error occurred.\n");
    }

    return 0;
}