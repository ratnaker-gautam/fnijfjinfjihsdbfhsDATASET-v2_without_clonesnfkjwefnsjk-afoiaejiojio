//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024
#define SSID_MAX_LENGTH 32

typedef struct {
    char ssid[SSID_MAX_LENGTH];
    int signal_strength;
} WiFiNetwork;

void printSeparator() {
    printf("=========================================\n");
}

void scanNetworks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[] = "nmcli -t -f SSID,SIGNAL device wifi list";
    
    // Execute the command to list Wi-Fi networks using nmcli
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        sscanf(buffer, "%31[^:]:%d", networks[*count].ssid, &networks[*count].signal_strength);
        (*count)++;
        if (*count >= MAX_NETWORKS) {
            break; // Avoid exceeding the max networks
        }
    }

    pclose(fp);
}

void displayNetworks(const WiFiNetwork networks[], int count) {
    printSeparator();
    printf(" Post-Apocalyptic Wi-Fi Signal Strength Analyzer\n");
    printSeparator();
    printf("Available Networks:\n");

    for (int i = 0; i < count; i++) {
        printf("SSID: %-32s | Signal Strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }

    printSeparator();
}

void analyzeSignalStrength(const WiFiNetwork networks[], int count) {
    if (count == 0) {
        printf("No networks found in this desolate wasteland.\n");
        return;
    }

    int bestSignal = -100; // Worst possible signal
    char *bestSSID = NULL;

    // Find the network with the best signal strength
    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength > bestSignal) {
            bestSignal = networks[i].signal_strength;
            bestSSID = networks[i].ssid;
        }
    }

    printf("Best Signal Found:\n");
    if (bestSSID) {
        printf("SSID: %s | Signal Strength: %d dBm\n", bestSSID, bestSignal);
    }
    else {
        printf("No suitable network detected in the ruins.\n");
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count;

    // The first step in this desolate world: scanning for Wi-Fi
    scanNetworks(networks, &count);

    // Display all available networks
    displayNetworks(networks, count);
    
    // Analyze and find the best signal strength
    analyzeSignalStrength(networks, count);
    
    printf("End of scan. Survival in the signal wasteland continues...\n");

    return EXIT_SUCCESS;
}