//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32

// Structure to hold Wi-Fi network details
typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength; // in dBm
} WiFiNetwork;

void impress_the_user() {
    printf("=== Welcome to the Wi-Fi Signal Strength Analyzer! ===\n");
    printf("Let me help you find the perfect Wi-Fi connection!\n");
    printf("Warning: May contain nerdy jokes and dad puns!\n");
}

void analyze_signal(int signal_strength) {
    if (signal_strength > -50) {
        printf("Wowza! Signal is at %d dBm. That's as strong as my coffee!\n", signal_strength);
    } else if (signal_strength > -70) {
        printf("Excellent! You've got a signal of %d dBm. Just like my favorite pizza!\n", signal_strength);
    } else if (signal_strength > -85) {
        printf("Hmm... %d dBm? You might need a Wi-Fi booster or a magic wand!\n", signal_strength);
    } else {
        printf("Yikes! At %d dBm, that signal is weaker than my motivation on a Monday!\n", signal_strength);
    }
}

void sort_networks(WiFiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                // Swap networks
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    impress_the_user();

    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Simulating fetching of networks. In a real situation, you would use iwlist or similar.
    printf("Fetching Wi-Fi networks...\n");

    // Fake data for testing
    strcpy(networks[0].ssid, "CoffeeHouseWiFi");
    networks[0].signal_strength = -30; // Excellent

    strcpy(networks[1].ssid, "MisterUnreliable");
    networks[1].signal_strength = -80; // Weak

    strcpy(networks[2].ssid, "SecureAndFast");
    networks[2].signal_strength = -60; // Good

    strcpy(networks[3].ssid, "WhereIsMyWiFi");
    networks[3].signal_strength = -75; // Fair

    strcpy(networks[4].ssid, "FBI_Surveillance_Van");
    networks[4].signal_strength = -90; // Poor

    network_count = 5;  // We've added 5 networks

    // Let's analyze the signal strengths!
    printf("\n==== The Results Are In! ====\n");

    for (int i = 0; i < network_count; i++) {
        printf("Network: %s with signal strength %d dBm\n", networks[i].ssid, networks[i].signal_strength);
        analyze_signal(networks[i].signal_strength);
    }

    // Sorting networks based on signal strength
    sort_networks(networks, network_count);

    printf("\n==== Sorted by Signal Strength (Best to Worst) ====\n");
    for (int i = 0; i < network_count; i++) {
        printf("Network: %s with signal strength %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }

    printf("\nThanks for using the Wi-Fi Signal Strength Analyzer, where we believe in strong signals and weak jokes!\n");

    return 0;
}