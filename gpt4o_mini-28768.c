//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define MAX_INFO_LENGTH 256

typedef struct {
    char ssid[SSID_LENGTH];
    char bssid[18]; // MAC address format xx:xx:xx:xx:xx:xx
    int signal_strength; // In dBm
    char encryption_type[MAX_INFO_LENGTH];
} WirelessNetwork;

void clearScreen(){
    printf("\033[H\033[J");
}

void displayNetworks(WirelessNetwork networks[], int count){
    clearScreen();
    printf("{-------------------} Wireless Networks Scanner {-------------------}\n\n");
    printf("Found %d networks:\n", count);
    printf("------------------------------------------------------------\n");
    printf("| %-32s | %-17s | %-15s | %-16s |\n", 
           "SSID", "BSSID", "Signal Strength", "Encryption Type");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        if (strlen(networks[i].ssid) > 0) {
            printf("| %-32s | %-17s | %-15d dBm | %-16s |\n", 
                   networks[i].ssid, networks[i].bssid, 
                   networks[i].signal_strength, networks[i].encryption_type);
        }
    }
    printf("------------------------------------------------------------\n");
}

int scanNetworks(WirelessNetwork networks[]) {
    FILE *fp;
    char path[MAX_INFO_LENGTH];

    // Execute the command to scan for networks
    fp = popen("nmcli -f SSID,BSSID,SIGNAL,SECURITY device wifi list", "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        return 0;
    }

    int count = 0;
    while (fgets(path, sizeof(path), fp) != NULL) {
        if (count >= MAX_NETWORKS) break;

        char *ssid = strtok(path, " ");
        char *bssid = strtok(NULL, " ");
        char *signal = strtok(NULL, " ");
        char *security = strtok(NULL, "\n");

        if (ssid && bssid && signal && security) {
            strncpy(networks[count].ssid, ssid, SSID_LENGTH);
            strncpy(networks[count].bssid, bssid, 18);
            networks[count].signal_strength = atoi(signal); // Convert to int
            strncpy(networks[count].encryption_type, security, MAX_INFO_LENGTH);
            count++;
        }
    }

    pclose(fp);
    return count;
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    memset(networks, 0, sizeof(networks)); // Clear the networks array

    printf("Initiating Wireless Network Scanner...\n");
    int networkCount = scanNetworks(networks);
    displayNetworks(networks, networkCount);

    return 0;
}