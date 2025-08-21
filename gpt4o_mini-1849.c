//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_BUFFER_SIZE 256

typedef struct {
    char ssid[50];
    int signal_strength; // Signal strength in dBm
} WiFiNetwork;

void clearScreen() {
    printf("\033[H\033[J");
}

void displayNetworks(WiFiNetwork *networks, int count) {
    clearScreen();
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("---------------------------------\n");
    printf("SSID                              Signal Strength (dBm)\n");
    printf("---------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("---------------------------------\n");
}

int fetchNetworks(WiFiNetwork *networks) {
    FILE *fp;
    char command[COMMAND_BUFFER_SIZE];
    char result[COMMAND_BUFFER_SIZE];
    int count = 0;

    // Run the iwlist command to get the access point's signal strength
    strcpy(command, "sudo iwlist wlan0 scan | grep -E 'ESSID|Quality'");

    // Open the command for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    while (fgets(result, sizeof(result), fp) != NULL) {
        if (strstr(result, "ESSID:")) {
            sscanf(result, " ESSID:\"%[^\"]\"", networks[count].ssid);
        } else if (strstr(result, "Quality")) {
            int quality;
            sscanf(result, " Quality=%d", &quality);
            networks[count].signal_strength = quality - 100; // Convert to dBm
            count++;
        }
        // Limit to MAX_NETWORKS
        if (count >= MAX_NETWORKS) {
            break;
        }
    }

    // Close the command
    pclose(fp);
    
    return count;
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count;

    while (1) {
        count = fetchNetworks(networks);
        if (count < 0) {
            fprintf(stderr, "Error fetching networks.\n");
            return 1;
        }

        displayNetworks(networks, count);
        printf("Press Ctrl+C to exit or the Enter key to refresh...\n");
        getchar();
    }

    return 0;
}