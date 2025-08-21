//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <errno.h>

#define WLAN_DEV "wlan0"
#define BUFFER_SIZE 2048

typedef struct {
    char ssid[32];
    int signal_strength;
    char encryption_type[20];
} WifiNetwork;

void scan_networks(WifiNetwork *networks, int *count) {
    FILE *fp;
    char command[1024];
    char buffer[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "sudo iwlist %s scan", WLAN_DEV);

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        if (strstr(buffer, "Cell") != NULL) {
            if (*count >= 100) break; // Limit to 100 networks

            sscanf(buffer, " Cell %*d - Address: %*s");
            fgets(buffer, sizeof(buffer) - 1, fp); // SSID line
            if (strstr(buffer, "ESSID:")) {
                sscanf(buffer, "        ESSID:\"%31[^\"]\"", networks[*count].ssid);
            }

            fgets(buffer, sizeof(buffer) - 1, fp); // Signal line
            if (strstr(buffer, "Quality")) {
                sscanf(buffer, "        Quality=%d/%*d", &networks[*count].signal_strength);
            }

            fgets(buffer, sizeof(buffer) - 1, fp); // Encryption line
            if (strstr(buffer, "Encryption")) {
                sscanf(buffer, "        Encryption key:%1s", networks[*count].encryption_type);
                if (strcmp(networks[*count].encryption_type, "on") == 0) {
                    strcpy(networks[*count].encryption_type, "WPA/WPA2");
                } else {
                    strcpy(networks[*count].encryption_type, "Open");
                }
            }

            (*count)++;
        }
    }
    
    pclose(fp);
}

void display_networks(WifiNetwork *networks, int count) {
    printf("========================================\n");
    printf("       Wi-Fi Network Scanner            \n");
    printf("========================================\n");
    printf("%-32s | %-16s | %s\n", "SSID", "Signal Strength", "Encryption");
    printf("========================================\n");
    for (int i = 0; i < count; ++i) {
        printf("%-32s | %-16d | %s\n", networks[i].ssid, networks[i].signal_strength, networks[i].encryption_type);
    }
    printf("========================================\n");
}

int main() {
    WifiNetwork networks[100];
    int network_count = 0;

    printf("Scanning for Wi-Fi networks...\n");
    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}