//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define WIFI_INTERFACE "wlan0"

// Structure to hold Wi-Fi network information
typedef struct {
    char ssid[32];
    int signal_strength;
} WifiNetwork;

// Function to execute the command and capture the output
void executeCommand(char *cmd, char *output) {
    FILE *fp;
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }
    fgets(output, BUFFER_SIZE, fp);
    pclose(fp);
}

// Function to parse the output string for Wi-Fi networks
int parseWifiNetworks(char *output, WifiNetwork networks[], int maxNetworks) {
    int count = 0;
    char *line = strtok(output, "\n");
    
    while (line != NULL && count < maxNetworks) {
        if (sscanf(line, "%31s %d", networks[count].ssid, &networks[count].signal_strength) == 2) {
            count++;
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

// Function to display Wi-Fi signal strengths
void displayWifiStrengths(WifiNetwork networks[], int count) {
    printf("\n\n     Wi-Fi Signal Strength Analyzer\n");
    printf("=====================================\n");
    printf("%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("=====================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("=====================================\n\n");
}

// Function to handle the termination signal (Ctrl+C)
void handleSignal(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting Wi-Fi Signal Strength Analyzer...\n");
        exit(0);
    }
}

// Main function to run the analyzer
int main() {
    signal(SIGINT, handleSignal);
    char command[BUFFER_SIZE];
    char output[BUFFER_SIZE];
    WifiNetwork networks[10];
    
    // Construct the command to retrieve Wi-Fi signal strengths
    snprintf(command, sizeof(command), "iwlist %s scan | grep 'ESSID\\|Signal level'", WIFI_INTERFACE);
    
    while (1) {
        usleep(5000000);  // Sleep for 5 seconds
        memset(output, 0, sizeof(output));
        
        // Execute the command
        executeCommand(command, output);
        
        // Parse the networks from the output
        int count = parseWifiNetworks(output, networks, 10);
        if (count > 0) {
            displayWifiStrengths(networks, count);
        } else {
            printf("No Wi-Fi networks found.\n");
        }
    }

    return 0;
}