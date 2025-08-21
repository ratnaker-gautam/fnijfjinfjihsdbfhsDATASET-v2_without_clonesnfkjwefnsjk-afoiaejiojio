//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_APS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} WiFiNetwork;

void clear_buffer() {
    // Clear the input buffer to avoid any unexpected behavior
    while (getchar() != '\n');
}

void get_signal_strength(WiFiNetwork *networks, int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // Using the 'iwlist' command to scan for available Wi-Fi networks
    fp = popen("iwlist wlan0 scan | grep 'ESSID\\|Signal'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Parse the ESSID and signal strength from the output
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        }
        
        if (strstr(buffer, "Signal:") != NULL) {
            sscanf(buffer, " Signal level=%d", &networks[*count].signal_strength);
            (*count)++;
        }
    }
    pclose(fp);
}

void display_networks(const WiFiNetwork *networks, int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-40s %s\n", "SSID", "Signal Strength (dBm)");
    printf("--------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-40s %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    WiFiNetwork networks[MAX_APS];
    int count = 0;

    while (1) {
        printf("Wi-Fi Signal Strength Analyzer\n");
        printf("-------------------------------\n");
        
        get_signal_strength(networks, &count);
        display_networks(networks, count);

        printf("\nPress 'r' to refresh or any other key to exit: ");
        char choice = getchar();
        clear_buffer();
        if (choice != 'r') {
            break;
        }
    }
    
    return 0;
}