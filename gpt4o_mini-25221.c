//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 512

typedef struct {
    char ssid[100];
    int signalStrength; // in dBm
} WiFiNetwork;

void printWiFiNetworks(WiFiNetwork networks[], int count) {
    printf("\n----- Wi-Fi Signal Strength Analysis -----\n");
    printf("| %-30s | %-15s |\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-30s | %-15d |\n", networks[i].ssid, networks[i].signalStrength);
    }

    printf("-------------------------------------------\n");
}

int readWiFiNetworks(WiFiNetwork networks[]) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    // Trigger the command to get Wi-Fi networks
    fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    // Read the output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (count >= MAX_NETWORKS) {
            printf("Maximum network limit reached. Only recording first %d networks.\n", MAX_NETWORKS);
            break;
        }

        // Parse SSID and Signal Strength
        char *ssid = strtok(buffer, " ");
        char *signal = strtok(NULL, " ");

        if (ssid && signal) {
            strncpy(networks[count].ssid, ssid, sizeof(networks[count].ssid) - 1);
            networks[count].ssid[sizeof(networks[count].ssid) - 1] = '\0';
            networks[count].signalStrength = atoi(signal);
            count++;
        }
    }
    
    // Close the file pointer
    pclose(fp);
    return count;
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int networkCount;

    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("We'll collect and display the available Wi-Fi networks and their signal strengths.\n\n");
    
    networkCount = readWiFiNetworks(networks);
    
    if (networkCount < 0) {
        printf("An error occurred while reading Wi-Fi networks.\n");
        return 1;
    }

    if (networkCount == 0) {
        printf("No Wi-Fi networks found. Please check your Wi-Fi connection!\n");
        return 0;
    }

    // Display the results
    printWiFiNetworks(networks, networkCount);
    
    printf("Thank you for using the Wi-Fi Signal Strength Analyzer!\n");
    printf("May your connections always be strong and stable!\n");
    
    return 0;
}