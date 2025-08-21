//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define LINE_LENGTH 256

typedef struct {
    char ssid[32];
    char quality[32];
    char frequency[32];
    char encryption[32];
} WirelessNetwork;

void parse_line(char *line, WirelessNetwork *network, int index) {
    if (strstr(line, "ESSID:") != NULL) {
        sscanf(line, " ESSID:\"%[^\"]\"", network[index].ssid);
    } else if (strstr(line, "Quality=") != NULL) {
        sscanf(line, " Quality=%[^ ]", network[index].quality);
    } else if (strstr(line, "Frequency:") != NULL) {
        sscanf(line, " Frequency:%[^ ]", network[index].frequency);
    } else if (strstr(line, "Encryption key:") != NULL) {
        if (strstr(line, "off")) {
            strcpy(network[index].encryption, "Open");
        } else {
            strcpy(network[index].encryption, "WEP/WPA");
        }
    }
}

void scan_networks(WirelessNetwork *networks, int *count) {
    FILE *fp;
    char line[LINE_LENGTH];
    *count = 0;
    
    // Use 'iwlist' to scan for wireless networks
    fp = popen("sudo iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        // For each line of output, parse the network info
        if (*count >= MAX_NETWORKS) {
            printf("Reached maximum network count of %d.\n", MAX_NETWORKS);
            break;
        }

        parse_line(line, networks, *count);
        
        if (strstr(line, "ESSID:") != NULL) {
            (*count)++;
        }
    }

    pclose(fp);
}

void display_networks(WirelessNetwork *networks, int count) {
    printf("\n--- Wireless Networks Found ---\n");
    printf("| %-32s | %-12s | %-12s | %-10s |\n", "SSID", "Quality", "Frequency", "Encryption");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-12s | %-12s | %-10s |\n",
               networks[i].ssid,
               networks[i].quality,
               networks[i].frequency,
               networks[i].encryption);
    }
    
    printf("---------------------------------------------------------\n");
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int count = 0;

    scan_networks(networks, &count);
    display_networks(networks, count);
    
    return 0;
}