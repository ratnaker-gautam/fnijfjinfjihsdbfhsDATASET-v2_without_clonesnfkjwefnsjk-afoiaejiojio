//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength;
} Network;

void display_signal_strength(int strength) {
    if (strength > -50) {
        printf("\033[1;32m"); // Green
    } else if (strength > -70) {
        printf("\033[1;33m"); // Yellow
    } else {
        printf("\033[1;31m"); // Red
    }
    printf("%d dBm", strength);
    printf("\033[0m\n"); // Reset color
}

void sort_networks(Network networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                Network temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    FILE *fp;
    char command[128];
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("🎉 Welcome to the Wi-Fi Signal Strength Analyzer! 🎉\n");
    printf("Scanning for available networks...\n");

    // Use iwlist to scan the networks
    strcpy(command, "iwlist wlan0 scan | grep -E 'ESSID|Signal' > networks.txt");
    system(command);

    // Open the file containing the scan results
    fp = fopen("networks.txt", "r");
    if (fp == NULL) {
        perror("Failed to open networks.txt");
        return EXIT_FAILURE;
    }

    // Read the scan results
    char line[256];
    while (fgets(line, sizeof(line), fp) && network_count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:")) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[network_count].ssid);
        } else if (strstr(line, "Signal level=")) {
            char *signal = strstr(line, "Signal level=");
            if (signal) {
                sscanf(signal, " Signal level=%d", &networks[network_count].signal_strength);
                network_count++;
            }
        }
    }

    fclose(fp);
    
    // Sort the networks based on their signal strength
    sort_networks(networks, network_count);

    // Display the sorted networks
    printf("\n📶 Available Wi-Fi Networks:\n");
    for (int i = 0; i < network_count; i++) {
        printf("%s: ", networks[i].ssid);
        display_signal_strength(networks[i].signal_strength);
    }

    printf("\n🙌 Thank you for using the Wi-Fi Signal Strength Analyzer! 🙌\n");

    // Clean up
    remove("networks.txt");
    return EXIT_SUCCESS;
}