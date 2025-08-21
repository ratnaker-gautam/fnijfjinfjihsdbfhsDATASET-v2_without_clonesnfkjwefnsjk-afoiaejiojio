//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LENGTH 32

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char bssid[18]; // 00:00:00:00:00:00
    int signal_strength; // in dBm
} Network;

void parse_networks(Network networks[], int *network_count) {
    FILE *fp;
    char line[256];

    fp = popen("nmcli -t -f SSID,BSSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *network_count = 0;

    while (fgets(line, sizeof(line)-1, fp) != NULL) {
        if (*network_count >= MAX_NETWORKS) {
            break;
        }

        char *token = strtok(line, ":");
        if (token != NULL) {
            strncpy(networks[*network_count].ssid, token, MAX_SSID_LENGTH);
        }

        token = strtok(NULL, ":");
        if (token != NULL) {
            strncpy(networks[*network_count].bssid, token, sizeof(networks[*network_count].bssid));
        }

        token = strtok(NULL, ":");
        if (token != NULL) {
            networks[*network_count].signal_strength = atoi(token);
        }

        (*network_count)++;
    }

    pclose(fp);
}

void print_networks(Network networks[], int network_count) {
    printf("\n%-30s %-20s %-15s\n", "SSID", "BSSID", "Signal Strength (dBm)");
    printf("----------------------------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20s %-15d\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("WiFi Network Scanner\n");
    printf("====================\n");

    // Execute network scanning
    parse_networks(networks, &network_count);

    // Print found networks
    if (network_count > 0) {
        print_networks(networks, network_count);
    } else {
        printf("No networks found.\n");
    }

    return 0;
}