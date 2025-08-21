//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <sys/types.h>
#include <sys/socket.h>

#define MAX_WIFI_NETWORKS 100
#define SSID_LENGTH 32
#define SIGNAL_THRESHOLD -70

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength; // in dBm
} WiFiNetwork;

void simulate_wifi_scan(WiFiNetwork networks[], int *count) {
    *count = 5; // Simulating 5 networks
    strcpy(networks[0].ssid, "Home_Network");
    networks[0].signal_strength = -50;

    strcpy(networks[1].ssid, "Office_Network");
    networks[1].signal_strength = -65;

    strcpy(networks[2].ssid, "Coffee_Shop");
    networks[2].signal_strength = -75;

    strcpy(networks[3].ssid, "Public_WiFi");
    networks[3].signal_strength = -85;

    strcpy(networks[4].ssid, "Neighbor_Network");
    networks[4].signal_strength = -90;
}

void display_wifi_networks(const WiFiNetwork networks[], int count) {
    printf("Scanning for Wi-Fi networks...\n");
    printf("========================================\n");
    printf("| %-20s | %-15s |\n", "SSID", "Signal Strength");
    printf("========================================\n");

    for (int i = 0; i < count; i++) {
        printf("| %-20s | %-15d dBm |\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("========================================\n");
}

void analyze_signal_strength(const WiFiNetwork networks[], int count) {
    printf("Analyzing Wi-Fi Signal Strength...\n");
    printf("========================================\n");
    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength > SIGNAL_THRESHOLD) {
            printf("✔️  %s is within range with signal strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
        } else {
            printf("❌  %s is weak with signal strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
        }
    }
    printf("========================================\n");
}

void sort_networks_by_signal(WiFiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    WiFiNetwork networks[MAX_WIFI_NETWORKS];
    int network_count = 0;

    simulate_wifi_scan(networks, &network_count);
    display_wifi_networks(networks, network_count);
    sort_networks_by_signal(networks, network_count);
    analyze_signal_strength(networks, network_count);

    // Holding the program to review the results
    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}