//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_LENGTH 256
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char signal_strength[8];
} Network;

Network networks[MAX_NETWORKS];
int network_count = 0;

void clear_networks() {
    for (int i = 0; i < MAX_NETWORKS; i++) {
        memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
        memset(networks[i].signal_strength, 0, sizeof(networks[i].signal_strength));
    }
    network_count = 0;
}

void parse_iwlist_output(char *line) {
    if (strstr(line, "ESSID:")) {
        char *ssid_start = strchr(line, '\"') + 1;
        char *ssid_end = strchr(ssid_start, '\"');
        if (ssid_end) {
            *ssid_end = '\0';
            strncpy(networks[network_count].ssid, ssid_start, sizeof(networks[network_count].ssid) - 1);
        }
    } else if (strstr(line, "signal:")) {
        // Example signal line: "         Signal level=-45 dBm"
        char *start = strstr(line, "level=") + 6;
        char *end = strchr(start, ' ');
        if (end) {
            *end = '\0';
            strncpy(networks[network_count].signal_strength, start, 7);
        }

        network_count++;
    }
}

void display_networks() {
    printf("Found %d networks:\n", network_count);
    printf("%-30s %-20s\n", "SSID", "Signal Strength (dBm)");
    printf("%s\n", "--------------------------------------");
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20s\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    clear_networks();
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    printf("Scanning for wireless networks...\n");

    // Execute the iwlist command to get details of wireless networks
    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return EXIT_FAILURE;
    }

    // Read the output of iwlist line by line
    while (fgets(line, sizeof(line), fp) != NULL) {
        parse_iwlist_output(line);
        
        // Print each parsed network's details immediately
        if (line[0] != '\0')
            printf("Parsing: %s", line);
    }

    // Close the command stream
    if (pclose(fp) == -1) {
        perror("Failed to close iwlist command");
        return EXIT_FAILURE;
    }

    display_networks();
    return EXIT_SUCCESS;
}