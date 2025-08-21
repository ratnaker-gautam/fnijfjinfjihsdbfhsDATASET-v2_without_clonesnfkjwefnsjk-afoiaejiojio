//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32
#define SIGNAL_BUFFER 100

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength;
} Network;

void read_signal_strength(Network *networks, int *count) {
    FILE *fp;
    char command[SIGNAL_BUFFER];
    
    // Execute command to retrieve Wi-Fi signal strength
    strcpy(command, "nmcli -t -f SSID,SIGNAL d wifi");
    fp = popen(command, "r");
    
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *count = 0;
    while (fgets(command, sizeof(command), fp) != NULL && *count < MAX_NETWORKS) {
        sscanf(command, "%31[^:]:%d", networks[*count].ssid, &networks[*count].signal_strength);
        (*count)++;
    }

    pclose(fp);
}

void display_networks(const Network *networks, int count) {
    printf("\n--- Wi-Fi Signal Strength Analyzer ---\n");
    printf("| %-30s | %-15s |\n", "SSID", "Signal Strength (%)");
    printf("| %-30s | %-15s |\n", "------------------------------", "---------------");
    
    for (int i = 0; i < count; i++) {
        printf("| %-30s | %-15d |\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void display_histogram(const Network *networks, int count) {
    printf("\n--- Signal Strength Histogram ---\n");
    for (int i = 0; i < count; i++) {
        int strength = networks[i].signal_strength;
        printf("%-30s | ", networks[i].ssid);
        
        // Each asterisk represents 5% signal strength
        for (int j = 0; j < strength / 5; j++) {
            printf("*");
        }

        for (int j = strength / 5; j < 20; j++) {
            printf(" ");
        }

        printf(" %d%%\n", strength);
    }
    printf("\n");
}

void sort_networks(Network *networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                Network temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int count = 0;

    read_signal_strength(networks, &count);
    sort_networks(networks, count);
    display_networks(networks, count);
    display_histogram(networks, count);

    return 0;
}