//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define MAX_NAME_LENGTH 100
#define MAX_SIGNAL_LENGTH 10

typedef struct {
    char ssid[MAX_NAME_LENGTH];
    char signal_strength[MAX_SIGNAL_LENGTH];
} WifiNetwork;

void clearScreen() {
    printf("\033[H\033[J");  // ANSI escape code to clear the screen
}

void greetUser() {
    printf("🌞 Hello there! Let's analyze the Wi-Fi signal strengths around you! 🌈\n");
    printf("========= Welcome to Wi-Fi Signal Strength Analyzer! =========\n\n");
}

void parseWifiData(char *data, WifiNetwork *networks, int *count) {
    char *line = strtok(data, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        } else if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%s", networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(WifiNetwork *networks, int count) {
    if (count == 0) {
        printf("🎉 Oops! No Wi-Fi networks found. Try again! 🎉\n");
        return;
    }
    
    printf("\n📡 Found %d Wi-Fi network(s):\n", count);
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("✨ SSID: %-30s | Signal Strength: %s dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("------------------------------------\n");
    printf("🥳 Scan complete! Enjoy your connectivity! 🥳\n");
}

int main() {
    clearScreen();
    greetUser();

    WifiNetwork networks[MAX_NETWORKS];
    int count = 0;

    char command[256];
    snprintf(command, sizeof(command), "iwlist scanning 2>/dev/null");

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        printf("😢 Error executing the command. Please check your permissions! 🌈\n");
        return 1;
    }

    char buffer[4096];
    fread(buffer, sizeof(char), sizeof(buffer), fp);
    pclose(fp);

    parseWifiData(buffer, networks, &count);
    displayNetworks(networks, count);

    return 0;
}