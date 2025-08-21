//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[100];
    int signalStrength;
} Network;

void parseLine(char *line, Network *network, int *count) {
    char *token;
    if (strstr(line, "ESSID:")) {
        token = strtok(line, "\"");
        token = strtok(NULL, "\"");
        strncpy(network[*count].ssid, token, sizeof(network[*count].ssid) - 1);
    }
    else if (strstr(line, "Signal level=")) {
        sscanf(line, " Signal level=%d", &network[*count].signalStrength);
        (*count)++;
    }
}

void scanNetworks(Network *networks, int *networkCount) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    *networkCount = 0;

    fp = popen("sudo iwlist scan 2>/dev/null | grep -E 'ESSID|Signal level'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parseLine(buffer, networks, networkCount);
    }

    pclose(fp);
}

void displayNetworks(Network *networks, int networkCount) {
    printf("%-30s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------------------------\n");
    for(int i = 0; i < networkCount; i++) {
        printf("%-30s | %d dBm\n", networks[i].ssid, networks[i].signalStrength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int networkCount = 0;

    printf("Scanning for Wi-Fi networks... \n");
    scanNetworks(networks, &networkCount);

    if (networkCount == 0) {
        printf("No Wi-Fi networks found.\n");
    } else {
        displayNetworks(networks, networkCount);
    }

    return 0;
}