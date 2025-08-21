//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[34]; // SSID of the network
    char mac[18]; // MAC address
    int signal_strength; // Signal strength
} NetworkInfo;

void parse_line(char *line, NetworkInfo *network) {
    char *ssid_start, *ssid_end, *signal_start;
    
    // Find SSID
    ssid_start = strstr(line, "ESSID:\"");
    if (ssid_start) {
        ssid_start += strlen("ESSID:\"");
        ssid_end = strchr(ssid_start, '\"');
        if (ssid_end) {
            *ssid_end = '\0'; // null-terminate the SSID string
            strncpy(network->ssid, ssid_start, sizeof(network->ssid) - 1);
            network->ssid[sizeof(network->ssid) - 1] = '\0'; // Ensure null-termination
        }
    }

    // Find MAC Address
    if (strstr(line, "Address:")) {
        sscanf(line, "%*s %*s %*s %*s %*s %*s %s", network->mac);
    }

    // Get Signal Strength
    signal_start = strstr(line, "Signal level=");
    if (signal_start) {
        sscanf(signal_start, "Signal level=%d", &network->signal_strength);
    }
}

void scan_wireless_networks() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    NetworkInfo networks[MAX_NETWORKS];
    int network_count = 0;

    // Execute the iwlist command to scan for networks
    fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        perror("Unable to run iwlist");
        return;
    }

    // Read line by line from command output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check if the line contains information about a new network
        if (strstr(buffer, "Cell")) {
            if (network_count < MAX_NETWORKS) {
                NetworkInfo network;
                memset(&network, 0, sizeof(NetworkInfo));
                strcpy(network.mac, buffer + 18); // Extract MAC address part
                network.mac[17] = '\0'; // Ensure null-termination
                networks[network_count++] = network;
            }
        }

        // Check for ESSID and Signal level
        if (network_count > 0) {
            parse_line(buffer, &networks[network_count - 1]);
        }
    }

    pclose(fp);

    // Printing out the network information
    printf("Available Wireless Networks:\n");
    printf("-----------------------------------------\n");
    printf("%-34s %-17s %s\n", "SSID", "MAC Address", "Signal Strength (dBm)");
    printf("-----------------------------------------\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-34s %-17s %d\n", networks[i].ssid, networks[i].mac, networks[i].signal_strength);
    }
}

int main() {
    // Check for root access
    if (getuid() != 0) {
        fprintf(stderr, "This program requires root privileges. Please run as root (sudo).\n");
        return 1;
    }

    scan_wireless_networks();
    return 0;
}