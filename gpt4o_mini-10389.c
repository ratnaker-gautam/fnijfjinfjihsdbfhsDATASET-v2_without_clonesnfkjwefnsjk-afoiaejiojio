//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_SSID_LENGTH 32
#define MAX_NETWORKS 50

// Structure to hold Wi-Fi network information
typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} WifiNetwork;

// Function to simulate scanning for Wi-Fi networks
int scan_wifi_networks(WifiNetwork *networks) {
    // In a real application, this would interface with system tools like `iwlist`
    // For demo purposes, we will generate simulated networks
    static const char *example_ssids[] = {
        "HomeWifi", "CoffeeShop", "LibraryFreeWiFi", "NeighborWifi", 
        "PublicNetwork123", "MySuperSecureWifi", "RandomSSID", "GuestWifi"
    };
    int available_networks = sizeof(example_ssids) / sizeof(example_ssids[0]);
    
    srand(time(NULL));
    
    for (int i = 0; i < available_networks; i++) {
        strcpy(networks[i].ssid, example_ssids[i]);
        // Generate random signal strength between -100 to -30
        networks[i].signal_strength = (rand() % 71) - 100; 
    }
    
    return available_networks;
}

// Function to display the networks
void display_networks(WifiNetwork *networks, int count) {
    printf("\n=================== Wi-Fi Networks ===================\n");
    printf("| %-20s | %-15s |\n", "SSID", "Signal Strength");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-20s | %-15d dBm |\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("=======================================================\n");
}

// Function to get the best network based on signal strength
WifiNetwork get_best_network(WifiNetwork *networks, int count) {
    WifiNetwork best_network = {"", -101}; // Initialize with very weak signal
    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength > best_network.signal_strength) {
            best_network = networks[i];
        }
    }
    return best_network;
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    
    printf("💡 Scanning for available Wi-Fi networks...\n");
    
    int count = scan_wifi_networks(networks);
    
    if (count <= 0) {
        printf("😱 No Wi-Fi networks found! Please check your settings.\n");
        return EXIT_FAILURE;
    }
    
    display_networks(networks, count);

    WifiNetwork best_network = get_best_network(networks, count);
    
    if (strlen(best_network.ssid) > 0) {
        printf("🎉 Best network detected: %s with a signal strength of %d dBm!\n", 
               best_network.ssid, best_network.signal_strength);
    } else {
        printf("🤔 Oops! No viable networks found.\n");
    }
    
    // Simulate connection to the best network
    printf("🔗 Attempting connection to %s...\n", best_network.ssid);

    // Fake connection logic
    sleep(2);
    printf("🌀 Connecting...\n");
    sleep(2);
    
    printf("🎊 Successfully connected to %s! Surf away!\n", best_network.ssid);
    
    return EXIT_SUCCESS;
}