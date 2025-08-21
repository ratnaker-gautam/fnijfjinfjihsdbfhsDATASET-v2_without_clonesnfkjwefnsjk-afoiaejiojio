//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} WiFiNetwork;

void get_wifi_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char command[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];
    
    // Command to scan Wi-Fi networks
    snprintf(command, sizeof(command), "nmcli -f SSID,SIGNAL dev wifi");
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL && *count < MAX_NETWORKS) {
        if (strlen(buffer) > 1) {
            sscanf(buffer, "%[^\t]\t%d", networks[*count].ssid, &networks[*count].signal_strength);
            (*count)++;
        }
    }
    pclose(fp);
}

void print_networks(WiFiNetwork networks[], int count) {
    printf("\nWi-Fi Networks Found:\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (%)");
    printf("----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("\n");
}

void sort_networks(WiFiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (networks[i].signal_strength < networks[j].signal_strength) {
                WiFiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

void find_strongest_network(WiFiNetwork networks[], int count) {
    if (count > 0) {
        printf("Strongest network: %s with %d%% signal strength.\n", networks[0].ssid, networks[0].signal_strength);
    } else {
        printf("No networks found.\n");
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    while (1) {
        get_wifi_networks(networks, &count);

        if (count > 0) {
            sort_networks(networks, count);
            print_networks(networks, count);
            find_strongest_network(networks, count);
        } else {
            printf("No Wi-Fi networks found. Please check your Wi-Fi connection.\n");
        }

        sleep(10); // Wait for 10 seconds before scanning again
    }

    return 0;
}