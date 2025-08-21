//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

// Function to fetch Wi-Fi signal strength
int fetch_signal_strength() {
    FILE *fp;
    char buffer[128];
    int signal_strength = 0;

    // Open the command to fetch Wi-Fi signal strength
    fp = popen("grep -m 1 'signal' /proc/net/wireless", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    // Read the command output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Extract signal strength from the line
        sscanf(buffer, "%*s %*s %*s %*s %d", &signal_strength);
    }

    // Close the pipe
    pclose(fp);
    
    if(signal_strength == 0){
        fprintf(stderr, "Unable to retrieve signal strength\n");
    }

    return signal_strength;
}

// Function to display different states of signal strength
void display_signal_strength(int strength) {
    printf("Analyzing Signal Strength...\n");
    printf("Current Signal Strength: %d dBm\n", strength);
    
    if (strength > -50) {
        printf("Status: Excellent signal!\n");
    } else if (strength <= -50 && strength > -70) {
        printf("Status: Good signal!\n");
    } else if (strength <= -70 && strength > -80) {
        printf("Status: Fair signal!\n");
    } else {
        printf("Status: Poor signal!\n");
    }
}

// Function to simulate continuous monitoring
void monitor_signal_strength() {
    int signal_strength;
    while (1) {
        signal_strength = fetch_signal_strength();
        if (signal_strength != -1) {
            display_signal_strength(signal_strength);
        }
        
        sleep(5); // Wait for 5 seconds before the next measurement
    }
}

int main() {
    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("This program will monitor your Wi-Fi signal strength periodically.\n");
    
    // Call the function to start monitoring
    monitor_signal_strength();

    return 0; // The end of our puzzling quest
}