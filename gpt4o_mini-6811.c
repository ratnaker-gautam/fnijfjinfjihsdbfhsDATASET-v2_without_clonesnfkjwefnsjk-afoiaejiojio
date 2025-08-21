//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
    char encryption[BUFFER_SIZE];
} WiFiNetwork;

void parse_network_info(char *line, WiFiNetwork *network) {
    if (strstr(line, "ESSID:")) {
        sscanf(line, " ESSID:\"%[^\"]\"", network->ssid);
    } else if (strstr(line, "Signal level=")) {
        sscanf(line, " Signal level=%d", &network->signal_strength);
    } else if (strstr(line, "Encryption key:")) {
        sscanf(line, " Encryption key:on", network->encryption);
        strcpy(network->encryption, "WEP");
    } else if (strstr(line, "Encryption key:off")) {
        strcpy(network->encryption, "Open");
    }
}

void display_networks(WiFiNetwork networks[], int count) {
    printf("\n%-30s %-20s %-10s\n", "SSID", "Signal Strength (dBm)", "Encryption");
    printf("---------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s %-20d %-10s\n", networks[i].ssid, networks[i].signal_strength, networks[i].encryption);
    }
}

int scan_wifi_networks(WiFiNetwork networks[]) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    fp = popen("iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return -1;
    }

    WiFiNetwork current_network;
    int valid_network = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell")) {
            if (valid_network && count < MAX_NETWORKS) {
                networks[count++] = current_network;
            }
            memset(&current_network, 0, sizeof(current_network));
            valid_network = 1;
        }

        parse_network_info(buffer, &current_network);
    }

    if (valid_network && count < MAX_NETWORKS) {
        networks[count++] = current_network;
    }

    pclose(fp);
    return count;
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("==============================\n");

    network_count = scan_wifi_networks(networks);
    if (network_count < 0) {
        fprintf(stderr, "Error scanning Wi-Fi networks\n");
        return EXIT_FAILURE;
    }

    display_networks(networks, network_count);
    
    return EXIT_SUCCESS;
}