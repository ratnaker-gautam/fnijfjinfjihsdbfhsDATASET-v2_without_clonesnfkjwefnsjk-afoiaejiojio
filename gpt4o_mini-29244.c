//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength; // in dBm
} WiFiNetwork;

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

int parse_line(char *line, WiFiNetwork *network) {
    char *ssid = strstr(line, "ESSID:\"");
    if (ssid) {
        ssid += strlen("ESSID:\"");
        char *end = strchr(ssid, '\"');
        if (end) {
            *end = '\0';
            strncpy(network->ssid, ssid, sizeof(network->ssid) - 1);
        }
    }

    char *signal = strstr(line, "Signal level=");
    if (signal) {
        signal += strlen("Signal level=");
        network->signal_strength = atoi(signal);
        return 1; // Network parsed successfully
    }
    return 0; // Failed to parse
}

void scan_wifi_networks(WiFiNetwork *networks, int *network_count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // System command to scan Wi-Fi networks
    fp = popen("iwlist wlan0 scan | grep -E 'ESSID|Signal level'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *network_count = 0;
    WiFiNetwork temp_network;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (parse_line(buffer, &temp_network)) {
            networks[*network_count] = temp_network;
            (*network_count)++;
            if (*network_count >= MAX_NETWORKS) break; // Avoid exceeding capacity
        }
    }

    pclose(fp);
}

void display_networks(const WiFiNetwork *networks, int network_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-15d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count;

    printf("Running Wi-Fi Signal Strength Analyzer...\n");

    scan_wifi_networks(networks, &network_count);
    display_networks(networks, network_count);

    // Optionally sort or analyze signal strengths further
    // For now, just return exit status 0
    return 0;
}