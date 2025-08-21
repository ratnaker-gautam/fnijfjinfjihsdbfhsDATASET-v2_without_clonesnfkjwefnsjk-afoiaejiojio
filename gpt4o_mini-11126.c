//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_LENGTH 10
#define BUFFER_SIZE 256

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char signal_strength[MAX_SIGNAL_LENGTH];
} Network;

void print_greeting() {
    printf("🎉 Welcome to the Cheerful Wi-Fi Signal Strength Analyzer! 🎉\n");
    printf("Let's find the best Wi-Fi networks around you! 🌐\n\n");
}

void print_network(Network net) {
    printf("☀️ SSID: %-30s | Signal Strength: %s\n", net.ssid, net.signal_strength);
}

void parse_networks(const char *buffer, Network networks[], int *count) {
    const char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            strncpy(networks[*count].ssid, line + 7, MAX_SSID_LENGTH);
            networks[*count].ssid[strcspn(networks[*count].ssid, "\"")] = '\0'; // Remove quotes
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, "Signal level=%s", networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void analyze_wifi_signals() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    char command[] = "sudo iwlist scan 2>/dev/null";
    char buffer[BUFFER_SIZE];

    printf("🔄 Scanning for Wi-Fi networks... Please wait! 🤗\n\n");

    FILE *fp = popen(command, "r");
    if (fp != NULL) {
        fread(buffer, sizeof(char), BUFFER_SIZE, fp);
        parse_networks(buffer, networks, &network_count);
        pclose(fp);
    } else {
        printf("🔴 Failed to scan for Wi-Fi networks! Please check your permissions.\n");
        return;
    }

    if (network_count == 0) {
        printf("😞 No networks found, maybe it's time for a nice walk! 🚶‍♂️\n");
    } else {
        printf("🏡 Found %d Wi-Fi networks! Let's see their strengths! 💪\n", network_count);
        for (int i = 0; i < network_count; i++) {
            print_network(networks[i]);
        }
    }
}

int main() {
    print_greeting();
    analyze_wifi_signals();
    printf("\n🎈 Thank you for using the Cheerful Wi-Fi Signal Strength Analyzer! 🎈\n");
    return 0;
}