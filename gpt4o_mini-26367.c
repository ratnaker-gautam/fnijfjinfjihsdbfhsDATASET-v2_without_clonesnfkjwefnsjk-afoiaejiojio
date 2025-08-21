//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 8

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signalQuality[MAX_SIGNAL_LEN];
} Network;

int parseNetworks(char *iwlistOutput, Network *networks) {
    int count = 0;
    char *line = strtok(iwlistOutput, "\n");
    
    while (line != NULL && count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            char *ssidStart = strstr(line, "\"") + 1; // Start after quote
            char *ssidEnd = strstr(ssidStart, "\"");
            if (ssidEnd != NULL) {
                *ssidEnd = '\0'; // Null terminate to isolate SSID
                strncpy(networks[count].ssid, ssidStart, MAX_SSID_LEN - 1);
                networks[count].ssid[MAX_SSID_LEN - 1] = '\0'; // Ensure string is null-terminated
            }
        }
        if (strstr(line, "Quality=") != NULL && count < MAX_NETWORKS) {
            char *qualityStart = strstr(line, "Quality=") + strlen("Quality=");
            char *endPtr = strchr(qualityStart, '/');
            if (endPtr != NULL) {
                *endPtr = '\0'; // Null terminate to isolate Quality
                strncpy(networks[count].signalQuality, qualityStart, MAX_SIGNAL_LEN - 1);
                networks[count].signalQuality[MAX_SIGNAL_LEN - 1] = '\0'; // Ensure string is null-terminated
                count++;
            }
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

void scanNetworks(Network *networks, int *networksCount) {
    char command[128];
    FILE *fp;
    char output[2048];

    // Execute the iwlist command to scan for networks
    fp = popen("iwlist scanning 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist scan.\n");
        return;
    }

    // Read the output of the command
    fread(output, sizeof(char), sizeof(output), fp);
    pclose(fp);

    // Parse the networks found
    *networksCount = parseNetworks(output, networks);
}

void displayNetworks(Network *networks, int networksCount) {
    printf("Available Wireless Networks:\n");
    printf("%-30s %s\n", "SSID", "Signal Quality");
    printf("%-30s %s\n", "------------------------------", "-------------");

    for (int i = 0; i < networksCount; i++) {
        printf("%-30s %s\n", networks[i].ssid, networks[i].signalQuality);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int networksCount = 0;

    // Scan for networks
    scanNetworks(networks, &networksCount);
    
    // Display the scanned networks
    displayNetworks(networks, networksCount);

    return 0;
}