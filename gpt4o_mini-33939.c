//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 2048

void parse_wireless_output(char *buffer) {
    char *line;
    line = strtok(buffer, "\n");
    
    printf("Available Wi-Fi Networks:\n");
    printf("%-30s %-20s %-20s\n", "SSID", "Signal Strength", "Encryption");

    while (line != NULL) {
        char *ssid = strstr(line, "ESSID: \"");
        char *signal = strstr(line, "Signal level=");
        char *encryption = strstr(line, "Encryption key:");

        if (ssid) {
            ssid += 8; // move pointer past "ESSID: \""
            char *end_ssid = strchr(ssid, '\"');
            if (end_ssid) {
                *end_ssid = '\0'; // terminate the string
            }
        }

        if (signal) {
            signal += 13; // move pointer past "Signal level="
            char *end_signal = strchr(signal, ' ');
            if (end_signal) {
                *end_signal = '\0'; // terminate the string
            }
        }

        if (encryption) {
            encryption += 15; // move pointer past "Encryption key:"
            char *end_encryption = strchr(encryption, ' ');
            if (end_encryption) {
                *end_encryption = '\0'; // terminate the string
            }
        }

        if (ssid && signal && encryption) {
            printf("%-30s %-20s %-20s\n", ssid, signal, encryption);
        }

        line = strtok(NULL, "\n");
    }
}

int main() {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Execute the iwlist command
    fp = popen("iwlist scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time and store it in buffer
    printf("Scanning for wireless networks...\n");
    fread(buffer, sizeof(char), sizeof(buffer) - 1, fp);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null-termination

    // Close the command stream
    pclose(fp);

    // Parse the output
    parse_wireless_output(buffer);

    return 0;
}