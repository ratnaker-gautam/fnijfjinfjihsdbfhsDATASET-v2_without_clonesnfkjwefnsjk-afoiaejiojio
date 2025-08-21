//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_SSID_LENGTH 32
#define MAX_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} WifiNetwork;

void parseNetworkInfo(char* line, WifiNetwork* network) {
    char* token = strtok(line, " ");
    if (token != NULL) {
        strncpy(network->ssid, token, MAX_SSID_LENGTH);
        network->ssid[MAX_SSID_LENGTH - 1] = '\0'; // Ensure null termination
    }
    
    token = strtok(NULL, " ");
    if (token != NULL) {
        network->signal_strength = atoi(token);
    }
}

void printNetworks(WifiNetwork* networks, int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int fetchWifiNetworks(WifiNetwork* networks) {
    FILE* fp;
    char buffer[256];
    int count = 0;

    // Use a shell command to scan Wi-Fi networks.
    fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    // Read output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (count >= MAX_NETWORKS) {
            break; // Prevent overflow
        }
        if (count > 0) { // Skip header line
            parseNetworkInfo(buffer, &networks[count - 1]);
            count++;
        } else {
            count++; // Increment to skip the header
        }
    }

    pclose(fp);
    return count - 1; // Exclude the header row
}

void sortNetworks(WifiNetwork* networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (networks[i].signal_strength < networks[j].signal_strength) {
                WifiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int count;

    count = fetchWifiNetworks(networks);
    if (count < 0) {
        return EXIT_FAILURE;
    }

    // Sort the networks by signal strength
    sortNetworks(networks, count);

    // Print the sorted network information
    printNetworks(networks, count);

    return EXIT_SUCCESS;
}