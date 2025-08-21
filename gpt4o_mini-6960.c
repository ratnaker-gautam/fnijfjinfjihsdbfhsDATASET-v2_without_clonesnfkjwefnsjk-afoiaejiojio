//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[50];
    char address[20];
    int quality;
    int signal_level;
} WirelessNetwork;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void parse_line(char *line, WirelessNetwork *network) {
    char *token;

    // Initialize network data
    memset(network, 0, sizeof(WirelessNetwork));

    // Get the SSID
    token = strtok(line, "\"");
    if (token != NULL) {
        strncpy(network->ssid, token, sizeof(network->ssid) - 1);
    }

    // Get the signal quality and level
    token = strtok(NULL, " ");
    if (token != NULL) {
        network->quality = atoi(token);
    }
    token = strtok(NULL, " ");
    if (token != NULL) {
        network->signal_level = atoi(token);
    }

    // Get the MAC address
    token = strtok(NULL, " ");
    if (token != NULL) {
        strncpy(network->address, token, sizeof(network->address) - 1);
    }
}

void scan_networks() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Open the pipe to execute the `iwlist` command
    fp = popen("iwlist wlan0 scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Parsing out the useful information
        if (strstr(buffer, "ESSID:") != NULL) {
            if (network_count < MAX_NETWORKS) {
                parse_line(buffer + 7, &networks[network_count]); // skip "ESSID: "
                network_count++;
            }
        }
    }

    // Close the pipe
    pclose(fp);

    // Display the networks
    printf("Available Wireless Networks:\n");
    for (int i = 0; i < network_count; ++i) {
        printf("Network %d:\n", i + 1);
        printf("  SSID: %s\n", networks[i].ssid);
        printf("  MAC Address: %s\n", networks[i].address);
        printf("  Quality: %d\n", networks[i].quality);
        printf("  Signal Level: %d dBm\n\n", networks[i].signal_level);
    }
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("=========================\n");
    scan_networks();
    return 0;
}