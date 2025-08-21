//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_NETWORKS 50
#define NETWORK_NAME_LENGTH 32

typedef struct {
    char ssid[NETWORK_NAME_LENGTH];
    char bssid[18];
    int signal_level;
} WiFiNetwork;

void scanNetworks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char command[] = "iwlist wlan0 scan | grep 'ESSID\\|Address\\|Signal level'";
    char buffer[256];
    int index = 0;

    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        return;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[index].ssid);
        } else if (strstr(buffer, "Address:") != NULL) {
            sscanf(buffer, " Address: %s", networks[index].bssid);
        } else if (strstr(buffer, "Signal level=") != NULL) {
            sscanf(buffer, " Signal level=%d", &networks[index].signal_level);
            index++;
        }

        if (index >= MAX_NETWORKS) {
            break;
        }
    }
    *count = index;  // Save the number of networks found
    pclose(fp);
}

void displayNetworks(WiFiNetwork networks[], int count) {
    printf("~*~*~ Wi-Fi Networks Available ~*~*~\n");
    printf("-----------------------------------------------------------\n");
    printf("%-35s %-20s %s\n", "SSID", "BSSID", "Signal Level (dBm)");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-35s %-20s %d dBm\n", networks[i].ssid, networks[i].bssid, networks[i].signal_level);
    }
    printf("-----------------------------------------------------------\n");
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("Scanning for Wi-Fi networks...\n");
    scanNetworks(networks, &count);
    
    if (count > 0) {
        displayNetworks(networks, count);
    } else {
        printf("No Wi-Fi networks found. Please check your wireless adapter.\n");
    }

    return 0;
}