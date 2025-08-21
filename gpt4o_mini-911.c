//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_OUTPUT_SIZE 4096
#define AP_INFO_LEN 256

void scan_wifi_networks() {
    char buffer[MAX_OUTPUT_SIZE];
    FILE *fp;

    // Execute the iwlist command to scan wireless networks
    fp = popen("iwlist wlan0 scan", "r");
    if (fp == NULL) {
        perror("popen error");
        exit(EXIT_FAILURE);
    }

    // Parse the output from iwlist
    printf("Scanning for wireless networks...\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Print the raw output line for debugging
        //printf("%s", buffer);

        if (strstr(buffer, "Cell") != NULL) {
            // Print access point information
            printf("\n--- Access Point ---\n");
            printf("%s", buffer);
        } else if (strstr(buffer, "ESSID") != NULL) {
            // Print ESSID (network name)
            char *essid_start = strchr(buffer, ':') + 1;
            char essid[AP_INFO_LEN];
            snprintf(essid, sizeof(essid), "%s", essid_start);
            essid[strcspn(essid, "\n")] = 0; // Remove newline character
            printf("ESSID: %s\n", essid);
        } else if (strstr(buffer, "Encryption") != NULL) {
            // Print encryption type
            char *encryption_start = strchr(buffer, ':') + 1;
            char encryption[AP_INFO_LEN];
            snprintf(encryption, sizeof(encryption), "%s", encryption_start);
            encryption[strcspn(encryption, "\n")] = 0; // Remove newline character
            printf("Encryption: %s\n", encryption);
        } else if (strstr(buffer, "Signal level") != NULL) {
            // Print signal level
            char *signal_start = strstr(buffer, "level") + 6; // Move past "level="
            char signal[AP_INFO_LEN];
            snprintf(signal, sizeof(signal), "%s", signal_start);
            signal[strcspn(signal, "\n")] = 0; // Remove newline character
            printf("Signal Level: %s\n", signal);
        }
    }

    // Close the file pointer
    if (pclose(fp) == -1) {
        perror("pclose error");
    }
}

void print_usage() {
    printf("Usage: wifi_scanner\n");
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        print_usage();
        return EXIT_FAILURE;
    }

    scan_wifi_networks();

    return EXIT_SUCCESS;
}