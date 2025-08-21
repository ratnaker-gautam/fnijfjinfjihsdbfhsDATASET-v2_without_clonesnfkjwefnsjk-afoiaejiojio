//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_BUFFER 256
#define COMMAND_SIZE 128

// Structure to hold Wi-Fi information
typedef struct {
    char ssid[MAX_BUFFER];
    int signalStrength; // in dBm
} WiFiInfo;

// Function to get Wi-Fi info using the `nmcli` command
int get_wifi_info(WiFiInfo *wifiList, int maxWiFi) {
    FILE *fp;
    char path[MAX_BUFFER];
    char command[COMMAND_SIZE];
    int count = 0;

    // Prepare the command to execute
    snprintf(command, sizeof(command), "nmcli -t -f IN-USE,SSID,SIGNAL dev wifi");

    // Execute the command and open a pipe to read the output
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    // Read the output a line at a time
    while (fgets(path, sizeof(path), fp) != NULL) {
        if (count >= maxWiFi) {
            break; // Prevent buffer overflow
        }
        // Split the line into IN-USE, SSID, and SIGNAL
        sscanf(path, "%*[^:]:%[^:]:%d", wifiList[count].ssid, &wifiList[count].signalStrength);
        count++;
    }

    // Close the pipe
    if (pclose(fp) == -1) {
        perror("Failed to close command stream");
        return -1;
    }

    return count; // Return the number of WiFi networks found
}

// Function to display Wi-Fi information
void display_wifi_info(WiFiInfo *wifiList, int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (dBm)");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15d\n", wifiList[i].ssid, wifiList[i].signalStrength);
    }
}

int main() {
    int max_wifi_count = 10;
    WiFiInfo *wifiList = malloc(max_wifi_count * sizeof(WiFiInfo));
    if (wifiList == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    int wifi_count = get_wifi_info(wifiList, max_wifi_count);
    if (wifi_count < 0) {
        free(wifiList);
        return EXIT_FAILURE;
    }

    display_wifi_info(wifiList, wifi_count);

    free(wifiList); // Free allocated memory
    return EXIT_SUCCESS;
}