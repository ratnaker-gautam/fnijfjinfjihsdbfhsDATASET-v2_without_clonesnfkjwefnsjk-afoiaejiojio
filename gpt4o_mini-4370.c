//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100
#define SSID_SIZE 32

typedef struct {
    char ssid[SSID_SIZE];
    char mac[18];
    int signal_quality;
} Network;

void clear_networks(Network networks[], int count) {
    for (int i = 0; i < count; i++) {
        memset(networks[i].ssid, 0, SSID_SIZE);
        memset(networks[i].mac, 0, 18);
        networks[i].signal_quality = 0;
    }
}

int get_networks(Network networks[]) {
    clear_networks(networks, MAX_NETWORKS);
    
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int network_count = 0;

    // Invoke the iwlist command
    fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    // Parse the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            if (network_count < MAX_NETWORKS) {
                sscanf(buffer, " ESSID:\"%[^\"]\"", networks[network_count].ssid);
            } else {
                break; // Exceeded MAX_NETWORKS limit
            }
        }
        if (strstr(buffer, "Address:")) {
            sscanf(buffer, " Address: %s", networks[network_count].mac);
        }
        if (strstr(buffer, "Quality=")) {
            sscanf(buffer, " Quality=%d", &networks[network_count].signal_quality);
            network_count++;
        }
    }

    pclose(fp);
    return network_count;
}

void display_networks(Network networks[], int count) {
    printf("%-30s %-18s %-15s\n", "SSID", "MAC Address", "Signal Quality");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-18s %d\n", networks[i].ssid, networks[i].mac, networks[i].signal_quality);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    printf("Wireless Network Scanner\n");
    printf("-------------------------\n");

    network_count = get_networks(networks);
    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No wireless networks found.\n");
    }

    return 0;
}