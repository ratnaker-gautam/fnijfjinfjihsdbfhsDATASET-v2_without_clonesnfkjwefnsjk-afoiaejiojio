//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_BUFFER_SIZE 1024
#define SSID_BUFFER_SIZE 128
#define MAX_NETWORKS 100

typedef struct {
    char ssid[SSID_BUFFER_SIZE];
    int signal_level;
} WiFiNetwork;

void scan_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    
    // Command to scan for networks
    fp = popen("nmcli -t -f ssid,signal dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *count = 0;
    
    // Read the output line by line
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        if (*count >= MAX_NETWORKS) {
            break; // Don't exceed max networks array size
        }
        
        // Parse SSID and signal level
        char *token = strtok(buffer, ":");
        if (token != NULL) {
            strncpy(networks[*count].ssid, token, SSID_BUFFER_SIZE);
            token = strtok(NULL, ":");
            if (token != NULL) {
                networks[*count].signal_level = atoi(token);
            }
            (*count)++;
        }
    }

    pclose(fp);
}

void display_networks(const WiFiNetwork networks[], int count) {
    printf(" 🎉🍀 Happy Wireless Network Scanner! 🍀🎉\n");
    printf("--------------------------------------------------\n");
    printf("Available Wi-Fi Networks:\n");

    if (count == 0) {
        printf("No networks found! 🌈🌧️ Try moving closer to your router!\n");
    } else {
        for (int i = 0; i < count; i++) {
            printf("SSID: %-30s Signal: %d%%\n", networks[i].ssid, networks[i].signal_level);
        }
    }
    printf("--------------------------------------------------\n");
    printf(" 🌟 Happy Scanning! Good luck connecting! 🌟\n");
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Starting Wi-Fi network scan... 🎊\n");
    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}