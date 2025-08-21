//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function prototype for signal strength analyzer
void analyze_signal_strength();

int main() {
    // Gratefully displaying a welcome message
    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("We appreciate your interest in analyzing Wi-Fi signals.\n");
    printf("Let's get started...\n\n");
    
    // Analyze Wi-Fi signal strength
    analyze_signal_strength();

    // Expressing gratitude
    printf("\nThank you for using the Wi-Fi Signal Strength Analyzer!\n");
    printf("We hope this helps you find a stronger connection.\n");
    
    return 0;
}

void analyze_signal_strength() {
    // Buffer for holding the command output
    char buffer[128];
    // File pointer for executing command output
    FILE *fp;

    // Command to execute
    const char *cmd = "sudo iwlist wlan0 scan | grep 'ESSID\\|Signal'";

    // Open the command for reading
    if ((fp = popen(cmd, "r")) == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Gratefully reading the output
    printf("Scanning for available Wi-Fi networks...\n");

    // Initialize counters
    int network_count = 0;

    // Reading the command output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check if the line contains ESSID
        if (strstr(buffer, "ESSID") != NULL) {
            // Display ESSID
            printf("Found Network: %s", buffer);
            network_count++;
        }

        // Check if the line contains Signal level
        if (strstr(buffer, "Signal") != NULL) {
            // Display Signal level
            printf("Signal Strength: %s", buffer);
        }
    }
  
    // Close the command
    pclose(fp);

    // Final result
    if (network_count == 0) {
        printf("\nNo Wi-Fi networks found. Please check your wireless adapter.\n");
    } else {
        printf("\nFound %d Wi-Fi network(s).\n", network_count);
    }
}