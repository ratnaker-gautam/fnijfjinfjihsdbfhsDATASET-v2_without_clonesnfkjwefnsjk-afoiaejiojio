//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[33];
    char signal_level[16];
} NetworkInfo;

void printNetworkInfo(NetworkInfo networks[], int count) {
    printf("\nAvailable Networks:\n");
    printf("%-32s %-15s\n", "SSID", "Signal Level");
    printf("%-32s %-15s\n", "----", "------------");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-15s\n", networks[i].ssid, networks[i].signal_level);
    }
}

int parseIwlistOutput(char *output, NetworkInfo networks[]) {
    char *line = strtok(output, "\n");
    int count = 0;

    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            char *start = strchr(line, '\"') + 1;
            char *end = strchr(start, '\"');
            if (end != NULL && count < MAX_NETWORKS) {
                snprintf(networks[count].ssid, end - start + 1, "%s", start);
                count++;
            }
        } else if (strstr(line, "Signal level=") != NULL) {
            char *start = strstr(line, "level=") + 6;
            char *end = strchr(start, 'd');
            if (end != NULL && count > 0) {
                snprintf(networks[count - 1].signal_level, end - start + 1, "%s", start);
            }
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

void scanWirelessNetworks() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    NetworkInfo networks[MAX_NETWORKS];
    int networkCount;

    // Execute the iwlist command to scan wireless networks
    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        printf("Failed to run iwlist command\n");
        exit(1);
    }

    // Read command output a line at a time - output it
    char output[BUFFER_SIZE * 10] = {0}; // To store all lines of output
    size_t outputLength = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strncat(output, buffer, sizeof(output) - outputLength - 1);
        outputLength += strlen(buffer);
    }

    // Close the command stream
    if (pclose(fp) == -1) {
        printf("Error closing command stream\n");
        exit(1);
    }

    // Parse the iwlist output
    networkCount = parseIwlistOutput(output, networks);
    printNetworkInfo(networks, networkCount);
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("-------------------------\n");
    scanWirelessNetworks();
    return 0;
}