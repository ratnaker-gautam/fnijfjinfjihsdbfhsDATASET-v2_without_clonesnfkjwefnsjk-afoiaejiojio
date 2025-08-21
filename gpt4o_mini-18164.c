//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_BUFFER_SIZE 256

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_level;
    char encryption_type[20];
} Network;

void parse_network(char *buffer, Network *network) {
    sscanf(buffer, "ESSID:\"%[^\"]\" Signal level=%d", network->ssid, &network->signal_level);
    
    // Simulate a detection of encryption type
    if (strstr(buffer, "WPA") != NULL) {
        strcpy(network->encryption_type, "WPA/WPA2");
    } else if (strstr(buffer, "WEP") != NULL) {
        strcpy(network->encryption_type, "WEP");
    } else {
        strcpy(network->encryption_type, "Open");
    }
}

void scan_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    *count = 0;

    fp = popen("iwlist wlan0 scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        if (strstr(buffer, "Cell") != NULL) {
            if (*count < MAX_NETWORKS) {
                fgets(buffer, sizeof(buffer) - 1, fp);
                parse_network(buffer, &networks[*count]);
                (*count)++;
            } else {
                printf("Maximum network limit reached.\n");
                break;
            }
        }
    }

    pclose(fp);
}

void display_networks(Network networks[], int count) {
    printf("+---------------------------+------------------+----------------+\n");
    printf("|          SSID             | Signal Level     | Encryption     |\n");
    printf("+---------------------------+------------------+----------------+\n");
    for (int i = 0; i < count; i++) {
        printf("| %-25s | %-16d | %-14s |\n", 
               networks[i].ssid, 
               networks[i].signal_level, 
               networks[i].encryption_type);
    }
    printf("+---------------------------+------------------+----------------+\n");
}

void statistics(Network networks[], int count) {
    int total_signal = 0;
    int wpa_count = 0, wep_count = 0, open_count = 0;

    for (int i = 0; i < count; i++) {
        total_signal += networks[i].signal_level;
        if (strcmp(networks[i].encryption_type, "WPA/WPA2") == 0) {
            wpa_count++;
        } else if (strcmp(networks[i].encryption_type, "WEP") == 0) {
            wep_count++;
        } else {
            open_count++;
        }
    }

    printf("\nStatistics:\n");
    printf("Total Networks Detected: %d\n", count);
    printf("Average Signal Level: %.2f\n", count > 0 ? (float)total_signal / count : 0);
    printf("Networks using WPA/WPA2: %d\n", wpa_count);
    printf("Networks using WEP: %d\n", wep_count);
    printf("Open Networks: %d\n", open_count);
}

int main() {
    Network networks[MAX_NETWORKS];
    int count = 0;

    scan_networks(networks, &count);
    display_networks(networks, count);
    statistics(networks, count);

    return 0;
}