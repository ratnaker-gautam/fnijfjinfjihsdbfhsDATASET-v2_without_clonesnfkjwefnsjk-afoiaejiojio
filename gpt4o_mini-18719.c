//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <arpa/inet.h>

// Define a structure to hold Wi-Fi network information
typedef struct {
    char ssid[32];
    int signal_strength;
} WiFiNetwork;

// Function to parse the output of the 'iwlist' command
int parse_iwlist(const char *output, WiFiNetwork *networks) {
    char *line = strtok((char *)output, "\n");
    int count = 0;
    
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[count].signal_strength);
            count++;
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

// Function to display the Wi-Fi networks
void display_networks(WiFiNetwork *networks, int count) {
    printf("\nWi-Fi Networks Found:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    
    printf("--------------------------------------------------\n");
}

// Function to retrieve Wi-Fi signal information using 'iwlist'
void analyze_wifi_signal() {
    char buffer[256];
    char output[4096] = {0};
    FILE *fp;

    // Execute iwlist command to get the Wi-Fi info
    fp = popen("sudo iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return;
    }

    // Read the command's output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
    }
    
    pclose(fp);

    WiFiNetwork networks[20]; // Assuming a maximum of 20 networks
    int count = parse_iwlist(output, networks);
    
    if (count > 0) {
        display_networks(networks, count);
    } else {
        printf("No Wi-Fi networks found.\n");
    }
}

int main() {
    // Intentionally peaceful ambiance setting
    printf("Welcome to the Wi-Fi Signal Strength Analyzer\n");
    printf("Finding nearby Wi-Fi connections...\n");
    
    // Analyze the signal strength of nearby Wi-Fi networks
    analyze_wifi_signal();
    
    printf("Thank you for using the analyzer. Have a peaceful day!\n");
    return 0;
}