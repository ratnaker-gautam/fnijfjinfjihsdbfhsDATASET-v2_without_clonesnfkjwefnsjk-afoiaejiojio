//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Wireless network interface name
#define INTERFACE "wlan0"

// Maximum number of access points to scan for
#define MAX_APS 10

// Structure to store access point information
typedef struct {
    char ssid[33];  // Service Set Identifier (network name)
    char bssid[18]; // Basic Service Set Identifier (MAC address)
    int channel;    // Channel on which the AP is operating
    int signal;     // Signal strength in dBm
} access_point_t;

// Function to scan for wireless networks
int scan_wireless_networks(access_point_t *aps, int max_aps) {
    // Initialize the list of access points
    for (int i = 0; i < max_aps; i++) {
        memset(&aps[i], 0, sizeof(access_point_t));
    }

    // Open the wireless network interface
    FILE *fp = fopen("/sys/class/net/" INTERFACE "/wireless/scan_results", "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    // Read the scan results
    char line[256];
    int num_aps = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the line
        char *ssid = strstr(line, "SSID:");
        if (ssid != NULL) {
            sscanf(ssid, "SSID:%32s", aps[num_aps].ssid);
        }

        char *bssid = strstr(line, "BSSID:");
        if (bssid != NULL) {
            sscanf(bssid, "BSSID:%17s", aps[num_aps].bssid);
        }

        char *channel = strstr(line, "channel:");
        if (channel != NULL) {
            sscanf(channel, "channel:%d", &aps[num_aps].channel);
        }

        char *signal = strstr(line, "signal:");
        if (signal != NULL) {
            sscanf(signal, "signal:%d", &aps[num_aps].signal);
        }

        // Increment the number of access points found
        num_aps++;

        // Check if we have reached the maximum number of access points
        if (num_aps >= max_aps) {
            break;
        }
    }

    // Close the wireless network interface
    fclose(fp);

    // Return the number of access points found
    return num_aps;
}

// Function to print the list of access points
void print_access_points(access_point_t *aps, int num_aps) {
    // Print the header
    printf("%-32s %-17s %-7s %-4s\n", "SSID", "BSSID", "Channel", "Signal");

    // Print the access points
    for (int i = 0; i < num_aps; i++) {
        printf("%-32s %-17s %-7d %-4d\n",
            aps[i].ssid,
            aps[i].bssid,
            aps[i].channel,
            aps[i].signal
        );
    }
}

// Main function
int main(void) {
    // Allocate memory for the list of access points
    access_point_t *aps = malloc(sizeof(access_point_t) * MAX_APS);
    if (aps == NULL) {
        perror("malloc");
        return -1;
    }

    // Scan for wireless networks
    int num_aps = scan_wireless_networks(aps, MAX_APS);
    if (num_aps < 0) {
        fprintf(stderr, "Error scanning for wireless networks\n");
        return -1;
    }

    // Print the list of access points
    print_access_points(aps, num_aps);

    // Free the memory allocated for the list of access points
    free(aps);

    return 0;
}