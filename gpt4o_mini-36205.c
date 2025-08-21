//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_LENGTH 256
#define SSID_LENGTH 32

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength;
} WifiNetwork;

void fetch_wifi_networks(WifiNetwork networks[], int *count) {
    FILE *fp;
    char command[COMMAND_LENGTH];
    char buffer[COMMAND_LENGTH];

    snprintf(command, sizeof(command), "iwlist wlan0 scanning | grep -E 'ESSID|Signal level'");

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    *count = 0;
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        char *signal_pos = strstr(buffer, "Signal level=");
        if (signal_pos != NULL) {
            sscanf(signal_pos, "Signal level=%d", &networks[*count].signal_strength);
            continue; // Skip to next line for the SSID
        }

        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[*count].ssid);
            (*count)++;
        }

        if (*count >= MAX_NETWORKS) {
            break;
        }
    }

    pclose(fp);
}

void display_networks(const WifiNetwork networks[], int count) {
    printf("\n🌟 Wi-Fi Signal Strength Analyzer 🌟\n");
    printf("   Here are the available networks:\n");
    printf("------------------------------------------------------\n");
    printf("| %-30s | Signal Strength (dBm) |\n", "SSID");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("| %-30s | %-22d |\n", networks[i].ssid, networks[i].signal_strength);
    }

    printf("------------------------------------------------------\n");
}

void display_advice(int signal_strength) {
    if (signal_strength > -50) {
        printf("✨ Awesome! The signal strength is excellent!\n");
    } else if (signal_strength > -67) {
        printf("😄 Good! You have a decent signal!\n");
    } else if (signal_strength > -70) {
        printf("🙂 Fair. You may experience some issues.\n");
    } else {
        printf("😕 Poor. You might want to move closer to the router!\n");
    }
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int count;

    fetch_wifi_networks(networks, &count);
    display_networks(networks, count);

    // Offer advice for each network found
    for (int i = 0; i < count; i++) {
        printf("\nFor network '%s':\n", networks[i].ssid);
        display_advice(networks[i].signal_strength);
    }

    printf("\n🌈 Thank you for using the Wi-Fi Signal Strength Analyzer! 🌈\n");
    return 0;
}