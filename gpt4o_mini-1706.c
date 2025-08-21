//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    char signal_level[32];
    char mac_address[18];
} WirelessNetwork;

void parse_network_info(const char *line, WirelessNetwork *network) {
    // Parsing logic to extract SSID, signal level, and MAC address
    if (strstr(line, "ESSID:") != NULL) {
        sscanf(line, " ESSID:\"%[^\"]\"", network->ssid);
    }
    if (strstr(line, "Signal level=") != NULL) {
        sscanf(line, " Signal level=%s", network->signal_level);
    }
    if (strstr(line, "Address:") != NULL) {
        sscanf(line, " Address: %s", network->mac_address);
    }
}

void display_networks(WirelessNetwork *networks, int count) {
    printf("%-32s %-12s %-17s\n", "SSID", "Signal Level", "MAC Address");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-12s %-17s\n", networks[i].ssid, networks[i].signal_level, networks[i].mac_address);
    }
}

int scan_wireless_networks(WirelessNetwork *networks) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    // Execute the iwlist command to scan for wireless networks
    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        return -1;
    }

    WirelessNetwork current_network;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell")) {
            // Found a new network cell; initialize the current_network struct
            if (count < MAX_NETWORKS) {
                memset(&current_network, 0, sizeof(current_network));
            }
        }
        parse_network_info(buffer, &current_network);
        
        // If all fields are filled, add to the list
        if (strlen(current_network.ssid) > 0 && 
            strlen(current_network.signal_level) > 0 && 
            strlen(current_network.mac_address) > 0) {
            networks[count++] = current_network;
        }
    }

    pclose(fp);
    return count;
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    
    int count = scan_wireless_networks(networks);
    if (count < 0) {
        return EXIT_FAILURE;
    }

    display_networks(networks, count);
    return EXIT_SUCCESS;
}