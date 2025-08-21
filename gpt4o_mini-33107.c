//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

// Function to get the signal strength using iwconfig command
void get_signal_strength(char *interface, int *signal_strength) {
    char command[BUFFER_SIZE];
    FILE *fp;

    // Construct the command
    snprintf(command, sizeof(command), "iwconfig %s | grep -i 'signal level'", interface);

    // Open the command for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    
    // Read the output line
    char result[BUFFER_SIZE];
    if (fgets(result, sizeof(result), fp) != NULL) {
        // Extract signal level
        char *token = strstr(result, "signal level=");
        if (token != NULL) {
            sscanf(token, "signal level=%d", signal_strength);
        } else {
            *signal_strength = -100;  // Default to -100 dBm if not found
        }
    } else {
        *signal_strength = -100; // Default value if there's an error
    }

    // Close the command stream
    pclose(fp);
}

// Function to determine color based on signal strength
const char* get_color(int signal_strength) {
    if (signal_strength >= -50) {
        return "\033[1;32m"; // Green - Excellent
    } else if (signal_strength >= -70) {
        return "\033[1;33m"; // Yellow - Fair
    } else if (signal_strength >= -85) {
        return "\033[1;36m"; // Cyan - Weak
    } else {
        return "\033[1;31m"; // Red - Poor
    }
}

// Main function to run the analyzer
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <wifi_interface>\n", argv[0]);
        return 1;
    }

    char *interface = argv[1];
    int signal_strength;
    
    while (1) {
        get_signal_strength(interface, &signal_strength);

        // Clear the terminal screen (optional)
        printf("\033[H\033[J");

        // Display the signal strength with color
        const char *color = get_color(signal_strength);
        printf("%sWi-Fi Signal Strength Analysis for '%s': %d dBm\033[0m\n", color, interface, signal_strength);
        
        // Sleep for 3 seconds before next measurement
        sleep(3);
    }

    return 0;
}