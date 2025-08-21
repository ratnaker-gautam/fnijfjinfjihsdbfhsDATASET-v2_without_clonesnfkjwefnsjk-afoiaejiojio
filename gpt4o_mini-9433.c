//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define COMMAND "sudo iwlist wlan0 scan"

void parse_networks(FILE *fp) {
    char buffer[BUFFER_SIZE];
    int network_count = 0;

    printf("Scanning for Wireless Networks...\n");
    printf("-------------------------------------------------------------\n");
    printf("%-20s %-20s %-20s %-20s\n", "SSID", "BSSID", "Signal", "Encryption");
    printf("-------------------------------------------------------------\n");

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            char ssid[50];
            sscanf(buffer, " ESSID:\"%[^\"]\"", ssid);
            printf("%-20s ", ssid);
            network_count++;
        }
        if (strstr(buffer, "Address:")) {
            char bssid[50];
            sscanf(buffer, "          Address: %s", bssid);
            printf("%-20s ", bssid);
        }
        if (strstr(buffer, "Quality=")) {
            int signal;
            sscanf(buffer, " Quality=%d", &signal);
            printf("%-20d ", signal);
        }
        if (strstr(buffer, "Encryption key:")) {
            if (strstr(buffer, "on")) {
                printf("%-20s\n", "WEP/WPA");
            } else {
                printf("%-20s\n", "Open");
            }
        }
    }
    printf("-------------------------------------------------------------\n");
    printf("Total Networks Found: %d\n", network_count);
}

int main() {
    FILE *fp;
    fp = popen(COMMAND, "r");

    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    parse_networks(fp);

    pclose(fp);
    return 0;
}