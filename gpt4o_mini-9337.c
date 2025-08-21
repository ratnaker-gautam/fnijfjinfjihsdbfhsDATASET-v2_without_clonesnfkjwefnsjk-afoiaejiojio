//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} WiFiNetwork;

int compare(const void *a, const void *b) {
    return ((WiFiNetwork *)b)->signal_strength - ((WiFiNetwork *)a)->signal_strength;
}

void fetch_wifi_data(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    *count = 0;

    // Execute the shell command to scan for WiFi networks
    fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    // Read the output of the command line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (*count >= MAX_NETWORKS) {
            break; // Limit to MAX_NETWORKS
        }
        // Tokenize the buffer to extract SSID and Signal Strength
        char *token = strtok(buffer, " ");
        if (token != NULL) {
            strncpy(networks[*count].ssid, token, BUFFER_SIZE - 1);
            token = strtok(NULL, " ");
            if (token != NULL) {
                networks[*count].signal_strength = atoi(token);
                (*count)++;
            }
        }
    }

    // Close the command stream
    pclose(fp);
}

void display_networks(WiFiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("SSID                                Signal Strength (dBm)\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-35s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void analyze_signal_strength(WiFiNetwork networks[], int count) {
    if (count == 0) {
        printf("No Wi-Fi networks found!\n");
        return;
    }

    // Sort the networks based on signal strength
    qsort(networks, count, sizeof(WiFiNetwork), compare);
    printf("\nAnalyzed Wi-Fi Signal Strength:\n");
    for (int i = 0; i < count; i++) {
        char *strength_category;
        if (networks[i].signal_strength >= -50) {
            strength_category = "Excellent";
        } else if (networks[i].signal_strength >= -60) {
            strength_category = "Good";
        } else if (networks[i].signal_strength >= -70) {
            strength_category = "Fair";
        } else {
            strength_category = "Weak";
        }
        printf("SSID: %-35s Strength: %d dBm - %s\n", 
                networks[i].ssid, networks[i].signal_strength, strength_category);
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("---------------------------------\n");

    // Fetch and analyze Wi-Fi data
    fetch_wifi_data(networks, &count);
    display_networks(networks, count);
    analyze_signal_strength(networks, count);

    return 0;
}