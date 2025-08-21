//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define INTERFACE_NAME "wlan0"  // Change this to your Wi-Fi interface name

void trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char) *str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char) *end)) end--;

    // Null terminate the string after whitespace
    *(end + 1) = '\0';
}

int get_signal_strength(char *signal_strength) {
    FILE *fp;
    char command[MAX_BUFFER_SIZE];
    char buffer[MAX_BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "iwconfig %s | grep 'Signal level='", INTERFACE_NAME);

    // Execute the command and open the pipe
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen failed");
        return -1;
    }

    // Read the output line by line
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Extract the signal strength
        char *level_pos = strstr(buffer, "Signal level=");
        if (level_pos) {
            sscanf(level_pos, "Signal level=%s", signal_strength);
            trim_whitespace(signal_strength);
        } else {
            strcpy(signal_strength, "Not found");
        }
    } else {
        strcpy(signal_strength, "No output");
    }

    // Clean up
    pclose(fp);

    return 0;
}

void display_signal_strength(const char *signal_strength) {
    if (strcmp(signal_strength, "Not found") == 0 || strcmp(signal_strength, "No output") == 0) {
        printf("Signal strength data unavailable.\n");
    } else {
        printf("Current Wi-Fi Signal Strength: %s dBm\n", signal_strength);
    }
}

int main(int argc, char *argv[]) {
    char signal_strength[50];

    while (1) {
        // Get the Wi-Fi signal strength
        if (get_signal_strength(signal_strength) == -1) {
            fprintf(stderr, "Error retrieving signal strength.\n");
            return EXIT_FAILURE;
        }

        // Display the signal strength
        display_signal_strength(signal_strength);

        // Wait for 5 seconds before the next check
        sleep(5);
    }

    return EXIT_SUCCESS;
}