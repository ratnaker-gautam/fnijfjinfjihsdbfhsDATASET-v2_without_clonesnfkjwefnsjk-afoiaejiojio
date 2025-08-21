//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define MAX_BUFFER 1024

typedef struct {
    char ssid[32];
    int signal_strength; // Signal strength in dBm
} WiFiNetwork;

void parseWiFiNetworks(char *buffer, WiFiNetwork networks[], int *network_count) {
    char *line = strtok(buffer, "\n");
    while (line != NULL && *network_count < MAX_NETWORKS) {
        // Assuming the format: "SSID: <SSID> Signal: <dBm>"
        sscanf(line, "SSID: %31[^\n] Signal: %d", networks[*network_count].ssid, &networks[*network_count].signal_strength);
        (*network_count)++;
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(WiFiNetwork networks[], int count) {
    printf("\n🎉 Wi-Fi Signal Strength Analyzer 🎉\n");
    printf("--------------------------------------\n");
    printf("%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("--------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s | %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("--------------------------------------\n");
}

int main() {
    printf("🚀 Scanning for Wi-Fi networks...\n");

    // This command may vary based on your system configuration; modify accordingly!
    char command[] = "nmcli -t -f ssid,signal dev wifi";  
    char buffer[MAX_BUFFER];
    FILE *pipe = popen(command, "r");

    if (pipe == NULL) {
        perror("Failed to run command");
        return 1;
    }

    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    fread(buffer, sizeof(char), MAX_BUFFER, pipe);
    parseWiFiNetworks(buffer, networks, &network_count);
    pclose(pipe);

    if (network_count == 0) {
        printf("😢 No Wi-Fi networks found!\n");
    } else {
        displayNetworks(networks, network_count);
    }

    return 0;
}