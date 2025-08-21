//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_STRENGTH_LEN 6

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signalStrength[MAX_SIGNAL_STRENGTH_LEN];
} Network;

void printNetworks(Network networks[], int count) {
    printf("\n%-35s %-10s\n", "SSID", "Signal Strength");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-35s %-10s\n", networks[i].ssid, networks[i].signalStrength);
    }
}

void scanNetworks(Network networks[], int *count) {
    FILE *fp;
    char path[1035];

    // Run the command to scan for networks
    fp = popen("nmcli -f SSID,SIGNAL device wifi list", "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    int index = 0;
    // Skip the header
    fgets(path, sizeof(path), fp);
    
    while (fgets(path, sizeof(path), fp) != NULL && index < MAX_NETWORKS) {
        // Split the output
        char *token = strtok(path, " ");
        if (token != NULL) {
            strncpy(networks[index].ssid, token, MAX_SSID_LEN - 1);
            networks[index].ssid[MAX_SSID_LEN - 1] = '\0'; // Null-terminate
        }

        // Get the signal strength
        token = strtok(NULL, " ");
        if (token != NULL) {
            strncpy(networks[index].signalStrength, token, MAX_SIGNAL_STRENGTH_LEN - 1);
            networks[index].signalStrength[MAX_SIGNAL_STRENGTH_LEN - 1] = '\0'; // Null-terminate
        }

        index++;
    }

    *count = index;
    pclose(fp);
}

int main(void) {
    Network networks[MAX_NETWORKS];
    int networkCount = 0;

    printf("Scanning for nearby wireless networks...\n\n");
    
    scanNetworks(networks, &networkCount);
    
    if (networkCount > 0) {
        printNetworks(networks, networkCount);
    } else {
        printf("No networks found.\n");
    }

    return 0;
}