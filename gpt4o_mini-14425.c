//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_WIFI_NETWORKS 100
#define SSID_LEN 33
#define RSSI_LEN 5

typedef struct {
    char ssid[SSID_LEN]; // SSID of the Wi-Fi network
    int rssi;           // Received Signal Strength Indicator
} WiFiNetwork;

WiFiNetwork wifiNetworks[MAX_WIFI_NETWORKS];
int networkCount = 0;
volatile sig_atomic_t stop = 0;

void handle_signal(int signal) {
    stop = 1; // Set stop flag to break out of loops
}

void clearScreen() {
    // Clearing the screen for a clean output
    printf("\033[H\033[J");
}

void displayNetworks() {
    clearScreen();
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("------------------------------\n");
    
    if (networkCount == 0) {
        printf("No Wi-Fi networks found!\n");
    } else {
        printf("%-30s %s\n", "SSID", "Signal Strength (dBm)");
        printf("-----------------------------------------\n");
        for (int i = 0; i < networkCount; i++) {
            printf("%-30s %d\n", wifiNetworks[i].ssid, wifiNetworks[i].rssi);
        }
    }
}

void parse_output(char *line) {
    WiFiNetwork network;
    char *token = strtok(line, " ");
    
    if (token != NULL) {
        // Extract SSID
        strncpy(network.ssid, token, SSID_LEN);
        token = strtok(NULL, " ");
        
        if (token != NULL) {
            // Extract RSSI
            network.rssi = atoi(token);
            wifiNetworks[networkCount++] = network;
        }
    }
}

void get_wifi_networks() {
    FILE *fp;
    char path[1035];
    
    // Executing shell command to get all Wi-Fi networks
    fp = popen("nmcli -t -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }
    
    while (fgets(path, sizeof(path) - 1, fp) != NULL) {
        parse_output(path);
    }
    
    pclose(fp);
}

void sort_networks() {
    for (int i = 0; i < networkCount - 1; i++) {
        for (int j = i + 1; j < networkCount; j++) {
            if (wifiNetworks[i].rssi < wifiNetworks[j].rssi) {
                // Swap
                WiFiNetwork temp = wifiNetworks[i];
                wifiNetworks[i] = wifiNetworks[j];
                wifiNetworks[j] = temp;
            }
        }
    }
}

int main() {
    signal(SIGINT, handle_signal); // Handle Ctrl+C

    while (!stop) {
        networkCount = 0; // Reset network count
        get_wifi_networks();
        sort_networks();
        displayNetworks();
        
        sleep(5); // Refresh the list every 5 seconds
    }

    printf("\nExiting Wi-Fi Signal Strength Analyzer...\n");
    return 0;
}