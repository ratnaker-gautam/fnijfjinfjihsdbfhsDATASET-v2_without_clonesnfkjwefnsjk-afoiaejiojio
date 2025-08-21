//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LEN 32
#define BUFFER_SIZE 256

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} Network;

void parse_iwconfig_output(char* output, Network networks[], int* count) {
    char* line = strtok(output, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:")) {
            // Extract the SSID
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        }
        if (strstr(line, "Signal level=")) {
            // Extract the signal strength
            sscanf(line, " Signal level=%d", &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int count) {
    printf("+--------------------------+\n");
    printf("| Wi-Fi Signal Strength    |\n");
    printf("+--------------------------+\n");
    printf("| %-28s | %-14s |\n", "SSID", "Signal Strength (dBm)");
    printf("+--------------------------+\n");

    for (int i = 0; i < count; i++) {
        printf("| %-28s | %-14d |\n", networks[i].ssid, networks[i].signal_strength);
    }

    printf("+--------------------------+\n");
}

int main() {
    FILE* fp;
    char output[BUFFER_SIZE];
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Execute the iwconfig command and capture the output
    fp = popen("iwconfig 2>&1", "r");
    if (fp == NULL) {
        perror("Failed to run iwconfig");
        return EXIT_FAILURE;
    }

    // Read the output of iwconfig
    char temp[BUFFER_SIZE];
    while (fgets(temp, sizeof(temp), fp) != NULL) {
        strncat(output, temp, BUFFER_SIZE - strlen(output) - 1);
    }
    pclose(fp);

    // Parse the output and populate the networks array
    parse_iwconfig_output(output, networks, &network_count);

    // Display the networks and their signal strengths
    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No Wi-Fi networks found.\n");
    }

    return EXIT_SUCCESS;
}