//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>

#define MAX_SSID_LEN 32
#define MAX_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength; // Signal strength out of 100
} WifiNetwork;

void list_available_networks(WifiNetwork networks[], int *count);
void sort_networks_by_strength(WifiNetwork networks[], int count);
void print_networks(const WifiNetwork networks[], int count);

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    while (1) {
        list_available_networks(networks, &network_count);
        sort_networks_by_strength(networks, network_count);
        print_networks(networks, network_count);
        
        printf("\nRefreshing in 5 seconds...\n");
        sleep(5);
    }

    return 0;
}

void list_available_networks(WifiNetwork networks[], int *count) {
    FILE *fp;
    char path[1035];
    
    // Clear previous networks
    *count = 0;

    // Execute the command to list networks
    fp = popen("nmcli -t -f ssid,sIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }
    
    // Read the output a line at a time
    while (fgets(path, sizeof(path)-1, fp) != NULL && (*count) < MAX_NETWORKS) {
        char *token = strtok(path, ":");
        if (token != NULL) {
            strncpy(networks[*count].ssid, token, MAX_SSID_LEN);
            token = strtok(NULL, ":");
            if (token != NULL) {
                networks[*count].signal_strength = atoi(token);
            }
            (*count)++;
        }
    }

    // Close the command output
    pclose(fp);
}

void sort_networks_by_strength(WifiNetwork networks[], int count) {
    // Simple Bubble Sort for the sake of example
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                WifiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

void print_networks(const WifiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (%)");
    printf("-----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}