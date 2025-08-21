//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LEN 32

typedef struct {
    char ssid[SSID_LEN];
    int signal_strength;
    char encryption[32];
} Network;

void executeCommand(const char *command, FILE **fp) {
    *fp = popen(command, "r");
    if (*fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }
}

void parseIwlistOutput(FILE *fp, Network networks[], int *networks_count) {
    char buffer[256];
    char *ptr;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            // Extract SSID
            ptr = strchr(buffer, '\"');
            if (ptr) {
                ptr++;
                sscanf(ptr, "%[^\"]", networks[*networks_count].ssid);
            }
        }
        else if (strstr(buffer, "Signal level=") != NULL) {
            // Extract signal strength
            sscanf(buffer, " Signal level=%d", &networks[*networks_count].signal_strength);
        }
        else if (strstr(buffer, "Encryption:") != NULL) {
            // Extract encryption type
            ptr = strstr(buffer, "Encryption:") + strlen("Encryption:");
            sscanf(ptr, "%[^\n]", networks[*networks_count].encryption);
            (*networks_count)++;
        }
    }
}

void printNetworks(Network networks[], int networks_count) {
    printf("Available Wireless Networks:\n");
    printf("%-30s %-15s %s\n", "SSID", "Signal Strength", "Encryption");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < networks_count; i++) {
        printf("%-30s %-15d %s\n", networks[i].ssid, networks[i].signal_strength, networks[i].encryption);
    }
}

int main() {
    FILE *fp;
    Network networks[MAX_NETWORKS];
    int networks_count = 0;

    const char *command = "sudo iwlist wlan0 scan"; // Change wlan0 to your wireless interface name
    executeCommand(command, &fp);
    parseIwlistOutput(fp, networks, &networks_count);
    pclose(fp);

    printNetworks(networks, networks_count);

    return 0;
}