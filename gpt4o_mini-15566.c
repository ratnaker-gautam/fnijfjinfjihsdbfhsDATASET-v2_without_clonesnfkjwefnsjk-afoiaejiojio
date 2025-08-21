//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define BUFFER_SIZE 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_level;
} Network;

void clearScreen() {
    printf("\033[H\033[J");
}

void printHeader() {
    printf("---------------------------------------------------\n");
    printf("| %-30s | %s |\n", "SSID", "Signal Level (dBm)");
    printf("---------------------------------------------------\n");
}

void printNetwork(Network network) {
    printf("| %-30s | %d dBm |\n", network.ssid, network.signal_level);
}

int getWifiNetworks(Network networks[]) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[] = "iwlist scan | grep -E 'ESSID|Signal level'";
    int count = 0;

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            // Process ESSID
            char *start = strstr(buffer, "\"") + 1;
            char *end = strstr(start, "\"");
            *end = '\0'; // Terminate string
            strncpy(networks[count].ssid, start, SSID_LENGTH);
        }
        if (strstr(buffer, "Signal level")) {
            // Process Signal level
            char *start = strstr(buffer, "level=") + 6;
            char *end = strstr(start, " dBm");
            *end = '\0'; // Terminate string
            networks[count].signal_level = atoi(start);
            count++;
        }
    }

    pclose(fp);
    return count;
}

void sortNetworks(Network networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (networks[i].signal_level < networks[j].signal_level) {
                Network temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    clearScreen();
    network_count = getWifiNetworks(networks);
    if (network_count < 0) {
        printf("Error retrieving networks.\n");
        return 1;
    }

    if (network_count == 0) {
        printf("No Wi-Fi networks found.\n");
        return 0;
    }

    sortNetworks(networks, network_count);
    printHeader();

    for (int i = 0; i < network_count; i++) {
        printNetwork(networks[i]);
    }

    printf("---------------------------------------------------\n");
    return 0;
}