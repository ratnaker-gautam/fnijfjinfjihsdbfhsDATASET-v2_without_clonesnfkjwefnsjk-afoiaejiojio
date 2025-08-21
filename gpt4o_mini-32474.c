//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    char signal_strength[4];
} Network;

// Function prototypes
void scan_wifi_networks(Network networks[], int *count);
void print_networks(Network networks[], int count);

int main(void) {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Scanning for wireless networks...\n");
    scan_wifi_networks(networks, &network_count);
    print_networks(networks, network_count);

    return 0;
}

void scan_wifi_networks(Network networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[] = "sudo iwlist wlan0 scan | grep 'ESSID\\|Quality'";
    fp = popen(command, "r");
    
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    int index = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            char *ssid_start = strstr(buffer, "\"") + 1;
            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end) {
                *ssid_end = '\0';
                strncpy(networks[index].ssid, ssid_start, 32);
            }
        } else if (strstr(buffer, "Quality")) {
            sscanf(buffer, "              Quality=%[^/]/", networks[index].signal_strength);
            index++;
        }

        if (index >= MAX_NETWORKS) break; // Limit to MAX_NETWORKS
    }
    
    *count = index;

    if (pclose(fp) == -1) {
        fprintf(stderr, "Error closing command stream\n");
        exit(1);
    }
}

void print_networks(Network networks[], int count) {
    printf("%-32s %s\n", "SSID", "Signal Strength");
    printf("==============================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %s%%\n", networks[i].ssid, networks[i].signal_strength);
    }
}