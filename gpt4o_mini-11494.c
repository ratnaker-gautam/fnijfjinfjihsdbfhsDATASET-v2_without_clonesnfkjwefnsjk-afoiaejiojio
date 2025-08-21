//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function declarations
void analyze_signal_strength();

int main() {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("*******************************\n");

    // Start analyzing signal strength
    analyze_signal_strength();

    return 0;
}

// Function to parse and analyze the output of iwlist
void analyze_signal_strength() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char *token;

    // Command to get the Wi-Fi interface and signal strength
    const char *command = "sudo iwlist scan";

    // Open the process for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Process the output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Look for SSID
        if (strstr(buffer, "ESSID:") != NULL) {
            token = strtok(buffer, ":");
            token = strtok(NULL, "\"");
            printf("SSID: %s\n", token);
        }

        // Look for Signal Level
        if (strstr(buffer, "Signal level=") != NULL) {
            token = strtok(buffer, "=");
            token = strtok(NULL, " ");
            printf("Signal Level: %s dBm\n", token);
        }
    }

    // Close the file pointer
    pclose(fp);

    // Print a separation line
    printf("*******************************\n");
}