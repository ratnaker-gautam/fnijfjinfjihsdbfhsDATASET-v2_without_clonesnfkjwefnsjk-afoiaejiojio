//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength;
} Network;

void parse_signal_strength(char *line, Network *network) {
    char *token;

    // Tokenize the line
    token = strtok(line, " ");
    strcpy(network->ssid, token);
    
    // Get the second token - signal strength
    token = strtok(NULL, " ");
    if (token != NULL) {
        network->signal_strength = atoi(token);
    } else {
        network->signal_strength = 0;
    }
}

void scan_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int index = 0;

    // Open the command to scan networks
    fp = popen("iwlist wlan0 scan | grep -E 'ESSID|Signal'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time and parse the networks
    while (fgets(buffer, sizeof(buffer)-1, fp) != NULL) {
        // Only process lines with ESSID and Signal
        if (strstr(buffer, "ESSID")) {
            parse_signal_strength(buffer, &networks[index]);
            index++;
        }
            
        if (index >= MAX_NETWORKS) {
            break;
        }
    }

    // Close command
    pclose(fp);
    *count = index;
}

void analyze_signal_strength(Network networks[], int count) {
    int i;

    printf("\nSurprise! Here is the signal strength of available networks:\n");
    printf("----------------------------------------------------------\n");
    printf("%-32s | Signal Strength\n", "SSID");
    printf("----------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-32s | %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("----------------------------------------------------------\n");
}

void sort_networks_by_strength(Network networks[], int count) {
    int i, j;
    Network temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                // Swap
                temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int count, i;

    scan_networks(networks, &count);
    sort_networks_by_strength(networks, count);

    analyze_signal_strength(networks, count);

    if (count == 0) {
        printf("Wow! No networks found. You might be in a Wi-Fi desert!\n");
    } else {
        printf("Absolutely astonishing! Found %d networks.\n", count);
    }

    return 0;
}