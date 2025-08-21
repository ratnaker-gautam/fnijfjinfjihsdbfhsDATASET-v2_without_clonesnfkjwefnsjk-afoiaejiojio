//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_AP 100
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 10

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signal_strength[MAX_SIGNAL_LEN];
} AccessPoint;

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes for clearing the screen
}

void displayAccessPoints(AccessPoint aps[], int count) {
    clearScreen();
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("-------------------------------\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15s\n", aps[i].ssid, aps[i].signal_strength);
    }
    printf("-------------------------------\n");
}

int getAccessPoints(AccessPoint aps[]) {
    FILE *fp;
    
    // Command to get Wi-Fi information
    fp = popen("nmcli -t -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    char buffer[512];
    int count = 0;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL && count < MAX_AP) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        char *token = strtok(buffer, ":");
        if (token) {
            strncpy(aps[count].ssid, token, MAX_SSID_LEN);
            token = strtok(NULL, ":");
            if (token) {
                strncpy(aps[count].signal_strength, token, MAX_SIGNAL_LEN);
            }
            count++;
        }
    }

    pclose(fp);
    return count;
}

void sortAccessPoints(AccessPoint aps[], int count) {
    for (int i = 0; i < count-1; i++) {
        for (int j = 0; j < count-i-1; j++) {
            // Comparing signal strengths
            if (atoi(aps[j].signal_strength) < atoi(aps[j+1].signal_strength)) {
                AccessPoint temp = aps[j];
                aps[j] = aps[j+1];
                aps[j+1] = temp;
            }
        }
    }
}

int main() {
    AccessPoint accessPoints[MAX_AP];
    int apCount;

    while (1) {
        apCount = getAccessPoints(accessPoints);
        if (apCount < 0) {
            return 1; // Exit on error
        }
        
        // Sorting Access Points by signal strength
        sortAccessPoints(accessPoints, apCount);
        
        // Display results
        displayAccessPoints(accessPoints, apCount);
        
        sleep(5); // Refresh every 5 seconds
    }

    return 0;
}