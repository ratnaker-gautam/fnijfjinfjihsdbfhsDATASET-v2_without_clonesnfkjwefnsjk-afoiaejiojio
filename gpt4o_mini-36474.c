//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[64];
    int signal_strength;
} Network;

void clear_networks(Network *networks, int count) {
    for (int i = 0; i < count; i++) {
        memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
        networks[i].signal_strength = 0;
    }
}

int get_wifi_networks(Network *networks) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int network_count = 0;

    // Execute the command to list Wi-Fi networks
    fp = popen("iwlist wlan0 scan | grep -E 'ESSID|Quality'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL && network_count < MAX_NETWORKS) {
        if (strstr(buffer, "ESSID") != NULL) {
            // Extract the SSID
            char *ssid_start = strstr(buffer, "\"") + 1;
            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end != NULL) {
                *ssid_end = '\0'; // Null terminate the string
                strcpy(networks[network_count].ssid, ssid_start);
            }
        }
        
        if (strstr(buffer, "Quality") != NULL) {
            // Extract the signal strength
            int quality;
            sscanf(buffer, " Quality=%d", &quality);
            networks[network_count].signal_strength = quality;
            network_count++;
        }
    }

    // Close the command stream
    pclose(fp);
    return network_count;
}

void display_networks(Network *networks, int count) {
    printf("------------------------------------------------\n");
    printf("                 Wi-Fi Networks                   \n");
    printf("------------------------------------------------\n");
    printf("%-30s | Signal Strength (dBm)\n", "SSID");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    
    printf("------------------------------------------------\n");
}

int main() {
    printf("Welcome to the Ultimate Wi-Fi Signal Strength Analyzer!\n");
    printf("Let's scan for nearby networks and get those signal vibes!\n");

    Network networks[MAX_NETWORKS];
    clear_networks(networks, MAX_NETWORKS);
    
    int count = get_wifi_networks(networks);
    
    if (count > 0) {
        display_networks(networks, count);
    } else {
        printf("Oops! No networks found. Are you connected to the internet?\n");
    }

    printf("Thank you for using the analyzer! Happy surfing!\n");
    return 0;
}