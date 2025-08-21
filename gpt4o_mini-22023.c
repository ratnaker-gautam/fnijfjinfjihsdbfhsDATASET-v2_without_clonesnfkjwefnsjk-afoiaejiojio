//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define INTERFACE_NAME "wlan0"

// Function to read the Wi-Fi signal strength
int read_signal_strength(const char *interface) {
    char command[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];
    
    // Create the command string for fetching signal strength
    snprintf(command, sizeof(command), "iwconfig %s", interface);
    
    // Open a pipe to execute the command
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    // Search for the signal strength in the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Signal level=") != NULL) {
            // Extract the signal strength value
            int signal_strength;
            sscanf(buffer, "%*[^=]=%d", &signal_strength);
            pclose(fp);
            return signal_strength;
        }
    }

    pclose(fp);
    return -1; // Signal strength not found
}

// Function to print the signal strength
void print_signal_strength(int strength) {
    if (strength == -1) {
        printf("Could not determine the signal strength.\n");
        return;
    }
    
    printf("Wi-Fi Signal Strength: %d dBm\n", strength);
    
    if (strength >= -50) {
        printf("Excellent Signal\n");
    } else if (strength >= -60) {
        printf("Good Signal\n");
    } else if (strength >= -70) {
        printf("Fair Signal\n");
    } else {
        printf("Weak Signal\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    const char *interface = INTERFACE_NAME;

    // Check if user provided an interface name
    if (argc > 1) {
        interface = argv[1];
    }

    printf("Analyzing Wi-Fi signal strength for interface: %s\n", interface);

    int signal_strength = read_signal_strength(interface);
    print_signal_strength(signal_strength);

    return 0;
}