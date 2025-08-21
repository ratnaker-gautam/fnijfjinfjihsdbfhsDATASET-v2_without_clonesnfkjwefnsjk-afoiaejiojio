//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SSID_LENGTH 32
#define MAX_NETWORKS 50

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength; // in dBm
} WiFiNetwork;

void fetch_wifi_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[128];
    *count = 0;

    // Use "nmcli" command to fetch Wi-Fi networks
    fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (*count >= MAX_NETWORKS) {
            printf("Maximum number of networks reached.\n");
            break;
        }
        
        char *ssid = strtok(buffer, " ");
        char *signal = strtok(NULL, " \n");

        if (ssid != NULL && signal != NULL) {
            strncpy(networks[*count].ssid, ssid, MAX_SSID_LENGTH);
            networks[*count].signal_strength = atoi(signal);
            (*count)++;
        }
    }

    pclose(fp);
}

void display_networks(const WiFiNetwork networks[], int count) {
    printf("%-32s  %s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void filter_strong_signals(const WiFiNetwork networks[], int count, int threshold) {
    printf("\nStrong Wi-Fi Networks (Signal Strength >= %d dBm):\n", threshold);
    printf("%-32s  %s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength >= threshold) {
            printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
        }
    }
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

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    fetch_wifi_networks(networks, &count);
    sort_networks(networks, count);
    display_networks(networks, count);

    int threshold = -70; // Example threshold for strong signals
    filter_strong_signals(networks, count, threshold);

    return 0;
}