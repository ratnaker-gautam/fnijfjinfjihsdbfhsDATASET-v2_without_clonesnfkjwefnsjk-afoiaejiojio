//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define LINE_LENGTH 50
#define MAX_ACCESS_POINTS 100

typedef struct {
    char ssid[LINE_LENGTH];
    char mac[LINE_LENGTH];
    char signal_quality[LINE_LENGTH];
    int signal_strength; // in dBm
} AccessPoint;

void clearBuffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void parseLine(char *line, AccessPoint *ap) {
    if (strstr(line, "ESSID:") != NULL) {
        sscanf(line, "          ESSID:\"%[^\"]\"", ap->ssid);
    } else if (strstr(line, "Address:") != NULL) {
        sscanf(line, "          Address: %s", ap->mac);
    } else if (strstr(line, "Quality=") != NULL) {
        sscanf(line, "          Quality=%*d/%*d  Signal level=%d dBm", &ap->signal_strength);
        snprintf(ap->signal_quality, sizeof(ap->signal_quality), "Signal level=%d dBm", ap->signal_strength);
    }
}

void displayAccessPoints(AccessPoint *aps, int count) {
    printf("\n%-30s%-20s%-25s\n", "SSID", "MAC Address", "Signal Quality");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s%-20s%-25s\n", aps[i].ssid, aps[i].mac, aps[i].signal_quality);
    }
}

int main() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    AccessPoint access_points[MAX_ACCESS_POINTS];
    int ap_count = 0;

    // Execute the iwlist command to get network details
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        return 1;
    }

    // Read output line by line
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        if (ap_count < MAX_ACCESS_POINTS) {
            parseLine(buffer, &access_points[ap_count]);
            if (strstr(buffer, "ESSID:") != NULL) {
                ap_count++;
            }
        }
    }
    
    // Close the file pointer
    pclose(fp);

    // Display collected access points
    displayAccessPoints(access_points, ap_count);

    return 0;
}