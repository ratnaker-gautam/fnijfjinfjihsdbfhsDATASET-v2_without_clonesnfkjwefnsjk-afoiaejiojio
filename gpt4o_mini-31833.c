//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INTERFACE_NAME "wlan0"

// Function to scan for wireless networks
void scan_networks() {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "sudo iwlist %s scan > scan_results.txt", INTERFACE_NAME);

    // Execute the command to scan networks
    int result = system(command);
    if (result != 0) {
        fprintf(stderr, "Failed to execute scan command\n");
        return;
    }

    FILE *file = fopen("scan_results.txt", "r");
    if (!file) {
        fprintf(stderr, "Failed to open scan results file\n");
        return;
    }

    // Process the results
    char buffer[BUFFER_SIZE];
    char ssid[64];
    int signal_level;
    while (fgets(buffer, sizeof(buffer), file)) {
        // Look for SSID line
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", ssid);
            printf("SSID: %s\n", ssid);
        }
        // Look for Signal level
        if (strstr(buffer, "Signal level=") != NULL) {
            sscanf(buffer, " Signal level=%d", &signal_level);
            printf("Signal Level: %d dBm\n", signal_level);
        }
        // Print a separator for clarity
        if (strstr(buffer, "Signal level=") != NULL || strstr(buffer, "ESSID:") != NULL) {
            printf("-------------------------\n");
        }
    }

    fclose(file);
    // Remove temporary results file
    remove("scan_results.txt");
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("Scanning for available wireless networks...\n");

    // Scan for networks
    scan_networks();

    printf("Scan complete!\n");
    return 0;
}