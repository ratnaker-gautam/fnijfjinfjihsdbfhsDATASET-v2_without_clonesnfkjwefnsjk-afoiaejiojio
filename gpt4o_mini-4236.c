//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APS 50
#define BUFFER_SIZE 256

typedef struct {
    char ssid[33];
    int quality;
    int signal_level;
} AccessPoint;

void parse_output(char *buffer, AccessPoint *ap) {
    char *index;
    char *ssid_start;

    // Extract SSID
    if ((index = strstr(buffer, "ESSID:")) != NULL) {
        index += 7; // Move past "ESSID:\""
        ssid_start = strchr(index, '\"');
        if (ssid_start) {
            sscanf(ssid_start + 1, "%[^\"]", ap->ssid);
        }
    }

    // Extract quality
    if ((index = strstr(buffer, "Quality=")) != NULL) {
        sscanf(index + 8, "%d", &ap->quality); // After "Quality="
    }

    // Extract signal level
    if ((index = strstr(buffer, "level=")) != NULL) {
        sscanf(index + 6, "%d", &ap->signal_level); // After "level="
    }
}

void display_access_points(AccessPoint *aps, int count) {
    printf("\n%-32s %-10s %s\n", "SSID", "Quality", "Signal Level (dBm)");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %-10d %d\n", aps[i].ssid, aps[i].quality, aps[i].signal_level);
    }
}

int scan_wifi(AccessPoint *aps) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    // Execute iwlist command
    fp = popen("iwlist wlan0 scan | grep -E 'Cell|ESSID|Quality|level'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        return -1;
    }

    // Read output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell")) {
            // On finding the start of a new cell, we can store information
            if (count < MAX_APS) {
                parse_output(buffer, &aps[count]);
                count++;
            }
        }
    }

    // Close the file pointer
    pclose(fp);
    return count;
}

int main() {
    AccessPoint aps[MAX_APS];
    int ap_count;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("Scanning for available networks...\n");

    // Scan for Wi-Fi networks
    ap_count = scan_wifi(aps);
    if (ap_count < 0) {
        return EXIT_FAILURE;
    }

    // Display the results
    display_access_points(aps, ap_count);

    return EXIT_SUCCESS;
}