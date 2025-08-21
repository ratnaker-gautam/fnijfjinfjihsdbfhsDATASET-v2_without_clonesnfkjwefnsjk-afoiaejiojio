//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_AP 20
#define SSID_LENGTH 32

typedef struct {
    char ssid[SSID_LENGTH];
    int signalStrength; // Signal strength in dBm
} AccessPoint;

// Function to retrieve the signal strength (simulated)
void getSignalStrength(AccessPoint *apArray, int *count) {
    FILE *fp;
    fp = popen("nmcli -t -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(1);
    }

    char buffer[256];
    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) && *count < MAX_AP) {
        sscanf(buffer, "%31[^:]:%d", apArray[*count].ssid, &apArray[*count].signalStrength);
        (*count)++;
    }
    pclose(fp);
}

// Function to represent strength with shapes
void displayStrength(AccessPoint apArray[], int count) {
    for (int i = 0; i < count; i++) {
        int strength = apArray[i].signalStrength;
        printf("SSID: %-32s | Signal: ", apArray[i].ssid);
        
        // Shift shapes based on signal strength
        if (strength >= -50) {
            printf("🌟🌟🌟🌟🌟 (Excellent)\n");
        } else if (strength >= -60) {
            printf("🌟🌟🌟🌟 (Good)\n");
        } else if (strength >= -70) {
            printf("🌟🌟🌟 (Fair)\n");
        } else if (strength >= -80) {
            printf("🌟🌟 (Weak)\n");
        } else {
            printf("🌟 (Very Weak)\n");
        }
    }
}

int main() {
    AccessPoint apArray[MAX_AP];
    int count = 0;

    while (1) {
        system("clear");
        printf("Wi-Fi Signal Strength Analyzer\n");
        printf("------------------------------\n");

        getSignalStrength(apArray, &count);
        displayStrength(apArray, count);
        
        printf("\nPress Ctrl+C to exit...\n");
        sleep(10); // Refresh every 10 seconds
    }

    return 0;
}