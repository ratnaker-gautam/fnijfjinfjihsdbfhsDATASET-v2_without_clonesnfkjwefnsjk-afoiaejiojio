//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_STRENGTH 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} Network;

void parse_iwlist_output(char *output, Network networks[], int *network_count) {
    char *line;
    char *pos = strtok(output, "\n");
    while (pos != NULL) {
        line = pos;
        if (strstr(line, "ESSID")) {
            // Extract SSID
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        }
        if (strstr(line, "Signal level")) {
            // Extract Signal level
            int signal_level;
            sscanf(line, " Signal level=%d", &signal_level);
            networks[*network_count].signal_strength = signal_level;
            (*network_count)++;
        }
        pos = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int network_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s | Signal Strength (dBm)\n", "SSID");
    printf("-----------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-32s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("-----------------------------------------\n");
}

int main() {
    char command[256];
    char output[4096];
    FILE *fp;
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Construct the iwlist scanning command
    strcpy(command, "sudo iwlist wlan0 scan 2>/dev/null");

    // Open the pipe to the command and read the output
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen");
        return 1;
    }

    // Read the output of iwlist
    fread(output, sizeof(char), sizeof(output), fp);
    pclose(fp);

    // Parse the output to find networks and their signal strengths
    parse_iwlist_output(output, networks, &network_count);

    // Display the networks
    display_networks(networks, network_count);
    
    return 0;
}