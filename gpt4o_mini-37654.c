//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_level;
    int quality;
} Network;

void scan_networks(Network networks[], int *network_count) {
    FILE *fp;
    char path[1035];
    char command[] = "sudo iwlist wlan0 scan | grep -E 'ESSID|Signal|Quality'";
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    *network_count = 0;

    while (fgets(path, sizeof(path), fp) != NULL) {
        if (strstr(path, "ESSID")) {
            char *ssid_start = strstr(path, "\"") + 1;
            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end) {
                *ssid_end = '\0'; // Terminate SSID string
                strncpy(networks[*network_count].ssid, ssid_start, MAX_SSID_LENGTH);
            }
        }

        if (strstr(path, "Signal level")) {
            int signal_level = 0;
            int quality = 0;

            sscanf(path, "%*s %*s %*s %*s %*s %*s %*s %*s %d/%d",
                   &quality, &signal_level);
            networks[*network_count].signal_level = signal_level;
            networks[*network_count].quality = quality;
            (*network_count)++;
        }

        // Limit to the maximum network count
        if (*network_count >= MAX_NETWORKS) {
            break;
        }
    }

    pclose(fp);
}

void print_networks(Network networks[], int network_count) {
    printf("Found Networks:\n");
    printf("%-32s %-15s %-10s\n", "SSID", "Signal Level", "Quality");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-15d %-10d\n", networks[i].ssid, networks[i].signal_level, networks[i].quality);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);

    if (network_count > 0) {
        print_networks(networks, network_count);
    } else {
        printf("No networks found.\n");
    }

    return 0;
}