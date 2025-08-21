//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define BUFFER_SIZE 256
#define MAX_SSID_LENGTH 32
#define MAX_AP_COUNT 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} AccessPoint;

// Function prototypes
void scan_access_points(AccessPoint *aps, int *count);
void display_signal_strength(AccessPoint *aps, int count);
int should_continue();

int main() {
    AccessPoint access_points[MAX_AP_COUNT];
    int count = 0;

    while (1) {
        scan_access_points(access_points, &count);
        display_signal_strength(access_points, count);

        if (!should_continue()) {
            break;
        }
    }

    return 0;
}

void scan_access_points(AccessPoint *aps, int *count) {
    char buffer[BUFFER_SIZE];
    FILE *fp;

    // Use the iwlist command to scan and collect information about Wi-Fi access points
    fp = popen("iwlist wlan0 scan | grep -E 'ESSID|Signal level'", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", aps[*count].ssid);
        }
        
        if (strstr(buffer, "Signal level") != NULL) {
            sscanf(buffer, " Signal level=%d", &aps[*count].signal_strength);
            (*count)++;
        }
    }

    pclose(fp);
}

void display_signal_strength(AccessPoint *aps, int count) {
    printf("\n--- Wi-Fi Access Points ---\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    for (int i = 0; i < count; i++) {
        printf("%-32s %d dBm\n", aps[i].ssid, aps[i].signal_strength);
    }
    printf("--------------------------\n");
}

int should_continue() {
    char choice;
    printf("Do you want to scan again? (y/n): ");
    scanf(" %c", &choice);
    return (choice == 'y' || choice == 'Y') ? 1 : 0;
}