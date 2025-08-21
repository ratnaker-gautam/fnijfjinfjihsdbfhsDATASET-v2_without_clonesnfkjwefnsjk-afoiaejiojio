//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define COMMAND_SIZE 256

typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength;
} Network;

void execute_command(const char *command, char *output, size_t size) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    fgets(output, size, fp);
    pclose(fp);
}

void scan_networks(Network networks[], int *count) {
    char command[COMMAND_SIZE];
    char output[COMMAND_SIZE];

    // Command to scan for networks
    snprintf(command, sizeof(command), "nmcli -t -f SSID,BSSID,SIGNAL dev wifi");
    execute_command(command, output, sizeof(output));

    char *line = strtok(output, "\n");
    while (line != NULL && *count < MAX_NETWORKS) {
        sscanf(line, "%31[^:]:%17[^:]:%d", networks[*count].ssid, networks[*count].bssid, &networks[*count].signal_strength);
        (*count)++;
        line = strtok(NULL, "\n");
    }
}

void print_networks(Network networks[], int count) {
    printf("\n--- Available Wi-Fi Networks ---\n");
    printf("| %-32s | %-17s | %s |\n", "SSID", "BSSID", "Signal Strength");
    printf("-------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-17s | %d dBm |\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
    printf("-------------------------------------------\n");
}

int main() {
    Network networks[MAX_NETWORKS];
    int count = 0;

    printf("🎉 Welcome to the Wi-Fi Scanner! 🎉\n");
    printf("Scanning for available networks, please wait...\n");

    // Scan for networks
    scan_networks(networks, &count);
    
    if (count > 0) {
        print_networks(networks, count);
    } else {
        printf("🚫 No Wi-Fi networks found! Please check your Wi-Fi is enabled.\n");
    }

    return 0;
}