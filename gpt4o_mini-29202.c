//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define COMMAND_SIZE 512
#define MAX_NETWORKS 100

typedef struct {
    char essid[BUFFER_SIZE];
    int signal_strength; // in dBm
} WifiNetwork;

void parse_iwlist_output(WifiNetwork networks[], int *network_count) {
    char command[COMMAND_SIZE];
    snprintf(command, sizeof(command), "iwlist scan 2>/dev/null");
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    char essid[BUFFER_SIZE] = {0};
    int signal = 0;
    *network_count = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", essid);
        } 
        else if (strstr(buffer, "Signal level=") != NULL) {
            sscanf(buffer, " Signal level=%d dBm", &signal);
            // Store network information
            if (*network_count < MAX_NETWORKS) {
                strcpy(networks[*network_count].essid, essid);
                networks[*network_count].signal_strength = signal;
                (*network_count)++;
            }
        }
    }

    pclose(fp);
}

void print_networks(WifiNetwork networks[], int network_count) {
    printf("Detected Wi-Fi Networks:\n");
    printf("%-30s %-15s\n", "ESSID", "Signal Strength (dBm)");
    printf("%-30s %-15s\n", "------------------------------", "------------------");

    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-15d\n", networks[i].essid, networks[i].signal_strength);
    }
}

void analyze_signal_strength(WifiNetwork networks[], int network_count) {
    int max_strength = -100;  // settings for weak signal
    int min_strength = 0;      // settings for strong signal
    int optimal_count = 0;

    printf("\nSignal Strength Analysis:\n");
    for (int i = 0; i < network_count; i++) {
        if (networks[i].signal_strength > max_strength) {
            max_strength = networks[i].signal_strength;
        }
        if (networks[i].signal_strength < min_strength) {
            min_strength = networks[i].signal_strength;
        }
        if (networks[i].signal_strength >= -70) {
            optimal_count++;
        }
    }

    printf("Strongest Signal Strength: %d dBm\n", max_strength);
    printf("Weakest Signal Strength: %d dBm\n", min_strength);
    printf("Number of optimal signals (>= -70 dBm): %d\n", optimal_count);
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    parse_iwlist_output(networks, &network_count);
    
    print_networks(networks, network_count);
    analyze_signal_strength(networks, network_count);

    return 0;
}