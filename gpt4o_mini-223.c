//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define MAC_LENGTH 18

typedef struct {
    char ssid[SSID_LENGTH];
    char bssid[MAC_LENGTH];
    int signal_strength;
} WiFiNetwork;

void parse_line(char *line, WiFiNetwork *network) {
    char *token;

    // Get SSID
    token = strtok(line, "\t");
    if (token) {
        strncpy(network->ssid, token, SSID_LENGTH);
    }

    // Get BSSID
    token = strtok(NULL, "\t");
    if (token) {
        strncpy(network->bssid, token, MAC_LENGTH);
    }

    // Get Signal Strength
    token = strtok(NULL, "\t");
    if (token) {
        network->signal_strength = atoi(token);
    }
}

void display_networks(WiFiNetwork networks[], int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-35s %-20s %-15s\n", "SSID", "BSSID", "Signal Strength (dBm)");
    printf("---------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-35s %-20s %-15d\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
}

int scan_wifi_networks(WiFiNetwork networks[]) {
    FILE *fp;
    char buffer[256];
    int count = 0;

    // Execute the 'iwlist' command to scan for networks
    fp = popen("iwlist wlan0 scan | grep 'ESSID\\|Address\\|Signal'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    WiFiNetwork current_network;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Clean buffer
        buffer[strcspn(buffer, "\n")] = 0;

        if (strstr(buffer, "ESSID:")) {
            parse_line(buffer, &current_network);
        } else if (strstr(buffer, "Address:")) {
            parse_line(buffer, &current_network);
        } else if (strstr(buffer, "Signal level=")) {
            parse_line(buffer, &current_network);
            networks[count++] = current_network;  // Store the complete network
        }
    }

    // Close the command stream
    pclose(fp);

    return count;
}

void sort_networks_by_signal_strength(WiFiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                // Swap
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count;

    count = scan_wifi_networks(networks);
    if (count == 0) {
        printf("No Wi-Fi networks found.\n");
        return 0;
    }

    sort_networks_by_signal_strength(networks, count);
    display_networks(networks, count);

    return 0;
}