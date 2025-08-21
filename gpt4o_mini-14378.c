//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_LENGTH 16

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char signal[MAX_SIGNAL_LENGTH];
} Network;

void clear_buffer(char *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = '\0';
    }
}

void parse_networks(FILE *fp, Network networks[], int *count) {
    char buffer[256];
    clear_buffer(buffer, sizeof(buffer));

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            char *ssid_start = strstr(buffer, ":") + 2; // 2 chars after the colon
            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end == NULL) {
                ssid_end = ssid_start + strlen(ssid_start); // Get until end of buffer
            }
            snprintf(networks[*count].ssid, MAX_SSID_LENGTH, "%.*s", (int)(ssid_end - ssid_start), ssid_start);
        } else if (strstr(buffer, "Signal level=") != NULL) {
            char *signal_start = strstr(buffer, "=") + 1;
            char *signal_end = strstr(signal_start, "dBm");
            snprintf(networks[*count].signal, MAX_SIGNAL_LENGTH, "%.*s", (int)(signal_end - signal_start), signal_start);
            (*count)++;
        }
    }
}

void display_networks(Network networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s | Signal Strength\n", "SSID");
    printf("----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %s\n", networks[i].ssid, networks[i].signal);
    }
}

Network find_best_signal(Network networks[], int count) {
    int best_index = 0;
    int best_signal = -100; // Initialize to a low signal level

    for (int i = 0; i < count; i++) {
        int signal_strength = atoi(networks[i].signal);
        if (signal_strength > best_signal) {
            best_signal = signal_strength;
            best_index = i;
        }
    }

    return networks[best_index];
}

int main() {
    FILE *fp;
    Network networks[MAX_NETWORKS];
    int count = 0;

    // Execute the command to get Wi-Fi information
    fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return 1;
    }

    parse_networks(fp, networks, &count);
    pclose(fp);

    if (count > 0) {
        display_networks(networks, count);
        Network best_network = find_best_signal(networks, count);
        printf("\nBest signal network: %s with signal strength: %s dBm\n", best_network.ssid, best_network.signal);
    } else {
        printf("No Wi-Fi networks found.\n");
    }

    return 0;
}