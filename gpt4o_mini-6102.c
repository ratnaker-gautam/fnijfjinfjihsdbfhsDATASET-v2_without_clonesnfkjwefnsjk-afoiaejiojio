//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdint.h>
#define MAX_NETWORKS 100
#define SSID_SIZE 32
#define BSSID_SIZE 18
#define CHANNEL_SIZE 4

typedef struct {
    char ssid[SSID_SIZE];
    char bssid[BSSID_SIZE];
    int signal_strength;
    char channel[CHANNEL_SIZE];
} Network;

void parse_scan_results(char *output, Network networks[], int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL && *count < MAX_NETWORKS) {
        if (strstr(line, "ESSID")) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        } else if (strstr(line, "Address")) {
            strcpy(networks[*count].bssid, line + 36);
        } else if (strstr(line, "Quality")) {
            sscanf(line, " Quality=%d/%*d", &networks[*count].signal_strength);
        } else if (strstr(line, "Channel")) {
            sscanf(line, " Channel %s", networks[*count].channel);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int count) {
    printf("Available Wireless Networks:\n");
    printf("%-32s %-17s %-15s %-7s\n", "SSID", "BSSID", "Signal Strength", "Channel");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-17s %-15d dBm %-7s\n", networks[i].ssid, networks[i].bssid, 
                networks[i].signal_strength, networks[i].channel);
    }
}

void scan_networks() {
    char command[128];
    snprintf(command, sizeof(command), "sudo iwlist wlan0 scan");
    
    FILE *fp;
    char buffer[2048];
    char output[2048] = {0};
    
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
    }

    pclose(fp);
    
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    parse_scan_results(output, networks, &network_count);
    display_networks(networks, network_count);
}

int main() {
    printf("🌐 Welcome to the Wondrous Wireless Network Scanner! 🌐\n");
    sleep(1);
    printf("🚀 Scanning for available networks...\n");
    sleep(2);

    scan_networks();

    printf("\n🔍 Scan completed. Have a great day connecting to WiFi!\n");
    return 0;
}