//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AP 50
#define SSID_LENGTH 32
#define LINE_LENGTH 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signalStrength;
} AccessPoint;

void parseLine(char *line, AccessPoint *ap) {
    char *signalStr = strstr(line, "Signal");
    if (signalStr) {
        sscanf(signalStr, "Signal level=%d", &ap->signalStrength);
        char *ssidStr = strstr(line, "ESSID:");
        if (ssidStr) {
            sscanf(ssidStr, "ESSID:\"%[^\"]\"", ap->ssid);
        }
    }
}

void sortAccessPoints(AccessPoint *aps, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (aps[j].signalStrength < aps[j + 1].signalStrength) {
                AccessPoint temp = aps[j];
                aps[j] = aps[j + 1];
                aps[j + 1] = temp;
            }
        }
    }
}

void displayAccessPoints(AccessPoint *aps, int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15d\n", aps[i].ssid, aps[i].signalStrength);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    AccessPoint aps[MAX_AP];
    char line[LINE_LENGTH];
    int apCount = 0;

    // Execute the command to get the list of Wi-Fi networks
    FILE *fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return 1;
    }

    // Parse the output
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (apCount < MAX_AP) {
            parseLine(line, &aps[apCount]);
            // Increment only if a valid Access Point was parsed
            if (aps[apCount].signalStrength) {
                apCount++;
            }
        } else {
            break;
        }
    }

    // Close the command output
    pclose(fp);

    // Sort access points based on signal strength
    sortAccessPoints(aps, apCount);

    // Display access points
    displayAccessPoints(aps, apCount);

    return 0;
}