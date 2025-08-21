//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32
#define SIGNAL_STRENGTH_LENGTH 6

typedef struct {
    char ssid[SSID_LENGTH];
    char signal_strength[SIGNAL_STRENGTH_LENGTH];
} WiFiNetwork;

void retrieve_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char path[1035];
    char command[] = "nmcli -t -f ssid,signal dev wifi";
    
    // Open the command for reading.
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }
    
    // Read the output a line at a time - output it.
    *count = 0;

    while (fgets(path, sizeof(path), fp) != NULL) {
        strtok(path, "\n"); // Remove newline character
        char *ssid = strtok(path, ":");
        char *strength = strtok(NULL, ":");
        
        if (ssid && strength) {
            strncpy(networks[*count].ssid, ssid, SSID_LENGTH);
            strncpy(networks[*count].signal_strength, strength, SIGNAL_STRENGTH_LENGTH);
            (*count)++;
        }
    }

    // Close the command
    pclose(fp);
}

void display_networks(const WiFiNetwork networks[], int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-32s %-10s\n", "SSID", "Signal (%)");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %-10s\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void analyze_signal_strength(const WiFiNetwork networks[], int count) {
    int min_strength = 100;
    int max_strength = -100;
    float average_strength = 0.0;
    
    for (int i = 0; i < count; i++) {
        int strength = atoi(networks[i].signal_strength);
        if (strength < min_strength) {
            min_strength = strength;
        }
        if (strength > max_strength) {
            max_strength = strength;
        }
        average_strength += strength;
    }

    if (count > 0) {
        average_strength /= count;
    }

    printf("\nSignal Strength Analysis:\n");
    printf("Minimum Strength: %d dBm\n", min_strength);
    printf("Maximum Strength: %d dBm\n", max_strength);
    printf("Average Strength: %.2f dBm\n", average_strength);
    
    if (count > 0) { 
        printf("\nRecommendation:\n");
        if (average_strength > -50) {
            printf("The signal strength is excellent. Enjoy your connection!\n");
        } else if (average_strength > -70) {
            printf("The signal strength is good, but consider moving closer to the router for better performance.\n");
        } else {
            printf("The signal strength is poor. Please check your connection and consider repositioning your router.\n");
        }
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    retrieve_networks(networks, &network_count);
    display_networks(networks, network_count);
    analyze_signal_strength(networks, network_count);

    return 0;
}