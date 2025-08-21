//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define COMMAND_LENGTH 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_level; // in dBm
} Network;

void scan_networks(Network networks[], int *count) {
    FILE *fp;
    char command[COMMAND_LENGTH];
    char buffer[COMMAND_LENGTH];

    // Command to execute iwlist to scan for wireless networks
    strcpy(command, "sudo iwlist wlan0 scan 2>/dev/null");

    // Run the command and open a pipe to the output
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    // Read the output a line at a time
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            // Extract SSID
            char *start = strstr(buffer, "\"") + 1;
            char *end = strstr(start, "\"");
            if (end != NULL) {
                strncpy(networks[*count].ssid, start, end - start);
                networks[*count].ssid[end - start] = '\0'; // Null-terminate the SSID
            }
        }

        if (strstr(buffer, "Signal level=") != NULL) {
            // Extract Signal Level
            sscanf(buffer, "Signal level=%d", &networks[*count].signal_level);
            (*count)++;
            if (*count >= MAX_NETWORKS) break; // Limit to MAX_NETWORKS
        }
    }

    // Close the command stream
    pclose(fp);
}

void display_networks(Network networks[], int count) {
    printf("\nAvailable Wireless Networks:\n");
    printf("-------------------------------------------------\n");
    printf("| %-32s | Signal Level (dBm) |\n", "SSID");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-18d |\n", networks[i].ssid, networks[i].signal_level);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    Network networks[MAX_NETWORKS];
    int count;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &count);
    display_networks(networks, count);

    return 0;
}