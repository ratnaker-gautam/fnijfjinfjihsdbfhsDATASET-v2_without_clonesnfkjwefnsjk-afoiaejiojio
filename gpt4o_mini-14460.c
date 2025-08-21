//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFF 1024
#define NETWORK_INFO "iwlist wlan0 scan 2>/dev/null"

// Function to check if the command execution was successful
void check_command_execution(int retval) {
    if (retval != 0) {
        printf("An error occurred while executing the command.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to parse the signal strength from the output
void parse_signal_strength(const char *buffer) {
    const char *signal_key = "Signal level=";
    char *signal_level;

    // Find the position of signal level
    if ((signal_level = strstr(buffer, signal_key)) != NULL) {
        signal_level += strlen(signal_key);
        
        // Extract signal strength value
        char signal_value[10];
        sscanf(signal_level, "%s", signal_value);
        
        printf("Detected Signal Strength: %s dBm\n", signal_value);
    } else {
        printf("Signal strength information not found.\n");
    }
}

// Function to analyze the Wi-Fi signal strength
void analyze_signal_strength() {
    FILE *fp;
    char buffer[MAX_BUFF];

    // Execute the command to list Wi-Fi networks
    fp = popen(NETWORK_INFO, "r");
    check_command_execution(fp == NULL ? -1 : 0);

    printf("Gratefully analyzing Wi-Fi networks...\n");

    // Read each line of the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Parse and print signal strength from relevant line
        if (strstr(buffer, "Signal level=") != NULL) {
            parse_signal_strength(buffer);
        }
    }

    // Close the file pointer
    pclose(fp);
}

// Main function to execute the program
int main() {
    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("Grateful for the opportunity to analyze your connection...\n");
    analyze_signal_strength();
    printf("Analysis complete. Thank you for allowing me to assist you!\n");
    return EXIT_SUCCESS;
}