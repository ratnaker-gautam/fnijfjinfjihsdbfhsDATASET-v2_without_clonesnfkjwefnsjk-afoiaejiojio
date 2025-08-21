//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_LENGTH 256

// Struct for storing network information
typedef struct {
    char ssid[32];
    char signal[12];
    char mac_address[18];
} Network;

// Function prototypes
void scanNetworks(Network networks[], int index);
void parseNetworkInfo(char *line, Network *network);
void printNetworks(Network networks[], int count);

int main() {
    Network networks[MAX_NETWORKS];
    printf("Starting Wireless Network Scanner...\n");
    
    // Start scanning networks
    scanNetworks(networks, 0);
    
    return 0;
}

void scanNetworks(Network networks[], int index) {
    if (index >= MAX_NETWORKS) {
        printNetworks(networks, index);
        return;
    }

    // Prepare command to scan for networks
    char command[COMMAND_LENGTH];
    snprintf(command, sizeof(command), "nmcli -t -f SSID,SIGNAL,BSSID device wifi list | grep -v '#' > networks.txt");
    
    // Execute the command to scan for networks
    int result = system(command);
    if (result != 0) {
        fprintf(stderr, "Failed to scan networks\n");
        return;
    }

    // Open the file containing the scanned networks
    FILE *file = fopen("networks.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open networks.txt for reading\n");
        return;
    }

    char line[COMMAND_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        parseNetworkInfo(line, &networks[index]);
        index++;
        if (index >= MAX_NETWORKS) {
            break;
        }
    }

    fclose(file);
    printNetworks(networks, index);
}

void parseNetworkInfo(char *line, Network *network) {
    char *ssid = strtok(line, ":");
    char *signal = strtok(NULL, ":");
    char *mac_address = strtok(NULL, ":");

    if (ssid && signal && mac_address) {
        strncpy(network->ssid, ssid, sizeof(network->ssid));
        strncpy(network->signal, signal, sizeof(network->signal));
        strncpy(network->mac_address, mac_address, sizeof(network->mac_address));
    }
}

void printNetworks(Network networks[], int count) {
    printf("Discovered Wireless Networks:\n");
    printf("%-30s %-10s %-20s\n", "SSID", "Signal", "MAC Address");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s %-10s %-20s\n", networks[i].ssid, networks[i].signal, networks[i].mac_address);
    }

    // Cleanup
    remove("networks.txt");
}