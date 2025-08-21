//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char SSID[100];
    char MAC[18];
    int signalStrength;
} Network;

void parseNetworkData(const char *data, Network *networks, int *count) {
    char *line, *tempData;
    tempData = strdup(data);
    
    line = strtok(tempData, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].SSID);
        } else if (strstr(line, "Address:") != NULL) {
            sscanf(line, " Address: %s", networks[*count].MAC);
        } else if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[*count].signalStrength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }

    free(tempData);
}

void displayNetworks(Network *networks, int count) {
    printf("Available Wireless Networks:\n");
    printf("%-35s %-20s %s\n", "SSID", "MAC Address", "Signal Strength (dBm)");
    printf("-----------------------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-35s %-20s %d\n", networks[i].SSID, networks[i].MAC, networks[i].signalStrength);
    }
}

void scanNetworks() {
    char command[] = "iwlist wlan0 scan 2>/dev/null";
    char buffer[BUFFER_SIZE];
    char data[BUFFER_SIZE * MAX_NETWORKS];
    data[0] = '\0';
    
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strncat(data, buffer, sizeof(data) - strlen(data) - 1);
    }
    
    pclose(fp);

    Network networks[MAX_NETWORKS];
    int count = 0;
    
    parseNetworkData(data, networks, &count);
    displayNetworks(networks, count);
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("=========================\n");

    scanNetworks();

    return 0;
}