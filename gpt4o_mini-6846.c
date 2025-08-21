//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SSID_LEN 32
#define MAX_NETWORKS 50

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} WiFiNetwork;

// Function prototypes
void parseSignalStrength(char *buffer, WiFiNetwork *networks, int *count);
void printSignalStrengths(WiFiNetwork *networks, int count);
void sortNetworksBySignalStrength(WiFiNetwork *networks, int count);

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;
    char buffer[1024];
    
    // Command to fetch Wi-Fi networks details
    FILE *fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error executing command\n");
        return EXIT_FAILURE;
    }

    // Read from the command output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parseSignalStrength(buffer, networks, &count);
    }
    
    pclose(fp);
    
    // Sort networks based on signal strength
    sortNetworksBySignalStrength(networks, count);
    
    // Print signal strengths
    printSignalStrengths(networks, count);
    
    return EXIT_SUCCESS;
}

// Function to parse the output of the nmcli command
void parseSignalStrength(char *buffer, WiFiNetwork *networks, int *count) {
    if (*count >= MAX_NETWORKS) {
        return; // Prevent overflow
    }

    char *token = strtok(buffer, " ");
    if (token != NULL) {
        strncpy(networks[*count].ssid, token, MAX_SSID_LEN);
        
        token = strtok(NULL, " \n");
        if (token != NULL) {
            networks[*count].signal_strength = atoi(token);
            (*count)++;
        }
    }
}

// Function to print Wi-Fi networks and their signal strengths
void printSignalStrengths(WiFiNetwork *networks, int count) {
    printf("Wi-Fi Signal Strengths:\n");
    printf("%-32s  %s\n", "SSID", "Signal Strength (%)");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

// Function to sort networks based on signal strength
void sortNetworksBySignalStrength(WiFiNetwork *networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                // Swap
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}