//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INTERFACES 10
#define MAX_SSID_LENGTH 32

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength; // in dBm
} WifiNetwork;

// Function to simulate fetching Wi-Fi networks and their signal strengths
int fetch_wifi_networks(WifiNetwork *networks) {
    // Simulate some networks
    strcpy(networks[0].ssid, "HappyHome");
    networks[0].signal_strength = -50; // Strong signal
    strcpy(networks[1].ssid, "CafeBrew");
    networks[1].signal_strength = -70; // Good signal
    strcpy(networks[2].ssid, "ParkFreeWiFi");
    networks[2].signal_strength = -85; // Fair signal
    strcpy(networks[3].ssid, "NeighborNet");
    networks[3].signal_strength = -90; // Weak signal

    return 4; // Number of networks found
}

// Function to display Wi-Fi networks cheerfully
void display_wifi_networks(WifiNetwork *networks, int count) {
    printf("🎉🎶 Hello, Wi-Fi Enthusiast! Let's check out the available networks! 🎶🎉\n\n");
    printf("| %-18s | %-14s |\n", "SSID", "Signal Strength");
    printf("|--------------------|----------------|\n");

    for (int i = 0; i < count; i++) {
        const char *strength_desc;

        if (networks[i].signal_strength > -60) {
            strength_desc = "Excellent 😊";
        } else if (networks[i].signal_strength > -70) {
            strength_desc = "Good 👍";
        } else if (networks[i].signal_strength > -80) {
            strength_desc = "Fair 🤔";
        } else {
            strength_desc = "Weak 😞";
        }

        printf("| %-18s | %-14d dBm | %-10s |\n", networks[i].ssid, networks[i].signal_strength, strength_desc);
    }

    printf("|--------------------|----------------|\n");
    printf("🎈 Happy surfing! Remember to connect responsibly! 🎈\n");
}

int main() {
    WifiNetwork networks[MAX_INTERFACES];
    int network_count;

    // Fetch Wi-Fi networks
    network_count = fetch_wifi_networks(networks);

    // Display the networks cheerfully
    display_wifi_networks(networks, network_count);

    return 0;
}