//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 50

typedef struct {
    char ssid[32];
    int signal_strength;
} WifiNetwork;

// Function declarations
void get_wifi_strengths(WifiNetwork networks[], int *count);
void parse_iwlist_output(const char *output, WifiNetwork networks[], int *count);
void print_networks(WifiNetwork networks[], int count);

// Main function
int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int count = 0;

    get_wifi_strengths(networks, &count);
    print_networks(networks, count);

    return 0;
}

// Function to retrieve Wi-Fi strengths
void get_wifi_strengths(WifiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    const char *command = "sudo iwlist scan 2>/dev/null"; // Command to get Wi-Fi info
    fp = popen(command, "r");

    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output of iwlist
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parse_iwlist_output(buffer, networks, count);
    }

    pclose(fp);
}

// Function to parse the output of iwlist
void parse_iwlist_output(const char *output, WifiNetwork networks[], int *count) {
    if (strstr(output, "ESSID:") != NULL) {
        char ssid[32];
        int signal_strength = -1;

        // Extract SSID
        sscanf(output, " ESSID:\"%[^\"]\"", ssid);
        
        // Get signal strength line
        if (strstr(output, "Signal level=") != NULL) {
            sscanf(strstr(output, "Signal level="), " Signal level=%d", &signal_strength);
        }

        // Store the network info
        if (signal_strength != -1 && *count < MAX_NETWORKS) {
            strcpy(networks[*count].ssid, ssid);
            networks[*count].signal_strength = signal_strength;
            (*count)++;
        }
    }
}

// Function to print discovered networks and their signal strengths
void print_networks(WifiNetwork networks[], int count) {
    printf("Discovered Wi-Fi Networks:\n");
    printf("%-32s  %s\n", "SSID", "Signal Strength (dBm)");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
    }

    if (count == 0) {
        printf("No Wi-Fi networks found.\n");
    }
}