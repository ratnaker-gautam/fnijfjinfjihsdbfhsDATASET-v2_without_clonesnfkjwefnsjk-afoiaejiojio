//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_level;
} WiFiNetwork;

void parseOutput(char *output, WiFiNetwork networks[], int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:")) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        } else if (strstr(line, "Signal:")) {
            sscanf(line, " Signal level=%d", &networks[*count].signal_level);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(WiFiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("==========================\n");
    for (int i = 0; i < count; ++i) {
        printf("#%d: SSID: %-20s Signal Level: %d dBm\n", i + 1, networks[i].ssid, networks[i].signal_level);
    }
    printf("==========================\n");
}

int main() {
    printf("✨ Welcome to the Wi-Fi Network Scanner! 🌐✨\n");
    printf("\nScanning for available networks...\n");

    FILE *fp;
    char output[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    // Execute the command to fetch available Wi-Fi networks
    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return 1;
    }

    // Read the output into the buffer
    char *ptr = output;
    while (fgets(ptr, sizeof(output) - (ptr - output), fp) != NULL) {
        ptr += strlen(ptr);
        if (ptr >= output + sizeof(output)) {
            break; // Avoid buffer overflow
        }
    }
    pclose(fp);

    // Parse the output to extract SSIDs and signal levels
    parseOutput(output, networks, &count);

    // Display the networks found
    displayNetworks(networks, count);

    printf("✨ Scan completed! Have a great day! 🌟\n");
    return 0;
}