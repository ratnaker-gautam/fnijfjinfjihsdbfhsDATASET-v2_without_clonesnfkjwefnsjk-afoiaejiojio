//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INTERFACE_NAME "wlan0"

void scan_wireless_networks() {
    char command[BUFFER_SIZE];
    sprintf(command, "sudo iwlist %s scan", INTERFACE_NAME);

    // Run the command
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen failed");
        return;
    }

    char buffer[BUFFER_SIZE];
    int network_count = 0;

    printf("Scanning for wireless networks...\n\n");

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check for network information
        if (strstr(buffer, "Cell") != NULL) {
            network_count++;
            printf("Network %d Information:\n", network_count);
        }

        // Print out relevant information
        if (strstr(buffer, "ESSID") != NULL) {
            char essid[BUFFER_SIZE];
            sscanf(buffer, " ESSID:\"%[^\"]\"", essid);
            printf("  ESSID: %s\n", essid);
        }

        if (strstr(buffer, "Channel:") != NULL) {
            int channel;
            sscanf(buffer, " Channel:%d", &channel);
            printf("  Channel: %d\n", channel);
        }

        if (strstr(buffer, "Quality") != NULL) {
            int quality;
            sscanf(buffer, " Quality=%d", &quality);
            printf("  Signal Quality: %d\n", quality);
        }

        if (strstr(buffer, "Encryption") != NULL) {
            printf("  Encryption: Supported\n");
        }
    }

    if (network_count == 0) {
        printf("No wireless networks found.\n");
    }

    pclose(fp);
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("This program scans and displays available wireless networks in range.\n");

    scan_wireless_networks();

    return 0;
}