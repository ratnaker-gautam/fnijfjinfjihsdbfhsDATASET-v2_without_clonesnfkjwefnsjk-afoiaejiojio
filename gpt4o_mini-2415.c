//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_AP 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[32];       // SSID of the access point
    char bssid[18];      // BSSID of the access point
    int signal_strength; // Signal strength in dBm
} AccessPoint;

// Function declarations
void scan_wifi_networks(AccessPoint *aps, int *num_aps);
void display_networks(AccessPoint *aps, int num_aps);
void sort_networks(AccessPoint *aps, int num_aps);

int main() {
    AccessPoint aps[MAX_AP];
    int num_aps = 0;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("------------------------------------\n");

    // Scan for available Wi-Fi networks
    scan_wifi_networks(aps, &num_aps);
    
    // Sort networks by signal strength
    sort_networks(aps, num_aps);
    
    // Display the found networks
    display_networks(aps, num_aps);

    return 0;
}

void scan_wifi_networks(AccessPoint *aps, int *num_aps) {
    FILE *fp = popen("nmcli -t -f active,ssid,bssid,signal dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (*num_aps >= MAX_AP) {
            break; // Avoid overflow
        }

        // Parse the output
        char active[2];
        sscanf(buffer, "%1s:%31[^:]:%17[^:]:%d", active, aps[*num_aps].ssid, aps[*num_aps].bssid, &aps[*num_aps].signal_strength);

        // Skip inactive networks
        if (active[0] == 'yes') {
            (*num_aps)++;
        }
    }

    pclose(fp);
}

void display_networks(AccessPoint *aps, int num_aps) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %-18s Signal Strength (dBm)\n", "SSID", "BSSID");
    printf("----------------------------------------------------\n");
    
    for (int i = 0; i < num_aps; i++) {
        printf("%-32s %-18s %d\n", aps[i].ssid, aps[i].bssid, aps[i].signal_strength);
    }
}

void sort_networks(AccessPoint *aps, int num_aps) {
    for (int i = 0; i < num_aps - 1; i++) {
        for (int j = 0; j < num_aps - i - 1; j++) {
            if (aps[j].signal_strength < aps[j + 1].signal_strength) {
                // Swap the access points
                AccessPoint temp = aps[j];
                aps[j] = aps[j + 1];
                aps[j + 1] = temp;
            }
        }
    }
}