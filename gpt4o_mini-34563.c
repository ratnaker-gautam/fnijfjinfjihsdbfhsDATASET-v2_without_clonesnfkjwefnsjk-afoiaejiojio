//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define INTERFACE_NAME "wlan0"

void analyze_signal_strength(const char *data) {
    char *signal_strength = strstr(data, "Signal level=");
    if (signal_strength) {
        signal_strength += strlen("Signal level="); // Move pointer to signal strength value
        char value[10];
        sscanf(signal_strength, "%s", value); // Read up to the next space
        printf("Surprise! The signal strength is detected as: %s\n", value);
        
        int strength = atoi(value); // Convert to integer for comparison
        if (strength < -90) {
            printf("Oops! Weak signal detected! You might want to move closer!\n");
        } else if (strength >= -90 && strength < -70) {
            printf("Not bad! Signal is decent around here!\n");
        } else if (strength >= -70 && strength < -50) {
            printf("Great! You're getting a strong signal!\n");
        } else {
            printf("Amazing! You are right next to the router!\n");
        }
    } else {
        printf("Surprise! Signal strength information could not be extracted!\n");
    }
}

void get_wifi_info() {
    FILE *fp;
    char buffer[MAX_BUFFER];

    // This command may need to be adjusted depending on wireless network configuration
    char command[MAX_BUFFER];
    snprintf(command, sizeof(command), "iwconfig %s", INTERFACE_NAME);

    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the result from the command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Print line for debug purpose
        // printf("Output: %s", buffer);
        analyze_signal_strength(buffer);
    }

    // Close the pipe
    pclose(fp);
}

int main() {
    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("Let's see if your connection is strong or weak...\n\n");
    
    get_wifi_info(); // Fetch the Wi-Fi info and analyze it

    printf("\nThank you for using the Wi-Fi Signal Strength Analyzer!\n");
    printf("Remember, a good connection can make all the difference!\n");
    return 0;
}