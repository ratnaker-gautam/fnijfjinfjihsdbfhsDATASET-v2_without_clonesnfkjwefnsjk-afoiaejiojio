//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 128
#define MAX_NETWORKS 50

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_level;
} WifiNetwork;

void parse_network_info(const char* line, WifiNetwork* network) {
    char* ssid_start = strstr(line, "ESSID:\"");
    char* signal_start = strstr(line, "Signal level=");

    if (ssid_start && signal_start) {
        // Extracting SSID
        ssid_start += 8;  // Move past "ESSID:\""
        char* ssid_end = strchr(ssid_start, '\"'); // Find the closing quote
        if (ssid_end) {
            size_t ssid_length = ssid_end - ssid_start;
            strncpy(network->ssid, ssid_start, ssid_length);
            network->ssid[ssid_length] = '\0'; // Null-terminate
        }

        // Extracting Signal level
        sscanf(signal_start, "Signal level=%d", &network->signal_level);
    }
}

int scan_wifi_networks(WifiNetwork networks[]) {
    FILE* fp;
    char path[BUFFER_SIZE];
    int network_count = 0;

    fp = popen("sudo iwlist wlan0 scanning 2>/dev/null", "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    while (fgets(path, sizeof(path), fp) != NULL) {
        if (strstr(path, "ESSID:")) {
            parse_network_info(path, &networks[network_count]);
            network_count++;
            if (network_count >= MAX_NETWORKS) {
                break; // Avoid overflowing the array
            }
        }
    }

    pclose(fp);
    return network_count;
}

void display_networks(WifiNetwork networks[], int count) {
    printf("\n******** Wi-Fi Networks ********\n");
    printf("%-30s | Signal Level (dBm)\n", "SSID");
    printf("------------------------------|------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s | %d dBm\n", networks[i].ssid, networks[i].signal_level);
    }
    
    printf("********************************\n");
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int network_count = scan_wifi_networks(networks);

    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No Wi-Fi networks found. Is your adapter on and scanning?\n");
    }

    return 0;
}