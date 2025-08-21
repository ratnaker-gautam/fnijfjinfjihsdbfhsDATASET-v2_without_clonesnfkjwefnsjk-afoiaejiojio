//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 50

typedef struct {
    char ssid[32];
    int signal_quality;
} WiFiNetwork;

void parse_iwlist_output(char *output, WiFiNetwork networks[], int *network_count) {
    char *line;
    line = strtok(output, "\n");
    int count = 0;

    while (line != NULL && count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
        }

        if (strstr(line, "Signal level=") != NULL) {
            int signal_level;
            sscanf(line, " Signal level=%d", &signal_level);
            networks[count].signal_quality = signal_level;
            count++;
        }

        line = strtok(NULL, "\n");
    }
    *network_count = count;
}

void display_networks(WiFiNetwork networks[], int network_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %-14s\n", "SSID", "Signal Quality");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-14d\n", networks[i].ssid, networks[i].signal_quality);
    }

    printf("--------------------------------------------------\n");
}

int main() {
    char command[] = "sudo iwlist scan 2>/dev/null";
    char output[BUFFER_SIZE] = {0};

    // Create the command output buffer
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output of the command
    while (fgets(output, sizeof(output), fp) != NULL) {
        strcat(output, output);
    }

    // Close the file pointer
    pclose(fp);

    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Parse the output to extract network information
    parse_iwlist_output(output, networks, &network_count);

    // Display the extracted networks
    display_networks(networks, network_count);

    return 0;
}