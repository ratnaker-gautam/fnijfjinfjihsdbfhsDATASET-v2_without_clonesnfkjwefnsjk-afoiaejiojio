//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <ifaddrs.h>
#include <netdb.h>

// Structure to hold information about detected networks 
typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength;
} Network;

// Function to retrieve the list of wireless networks 
void scan_networks(Network *networks, int *count) {
    FILE *fp;
    char buffer[256];
    int index = 0;

    // Using the iwlist command to fetch wireless networks
    fp = popen("sudo iwlist wlan0 scan | grep -E 'ESSID|Address|Signal'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[index].ssid);
        } else if (strstr(buffer, "Address:")) {
            sscanf(buffer, " Address: %s", networks[index].bssid);
        } else if (strstr(buffer, "Signal")) {
            sscanf(buffer, " Signal level=%d", &networks[index].signal_strength);
            index++;
        }
    }
    pclose(fp);
    *count = index;
}

// Function to display the network info in a futuristic style
void display_networks(Network *networks, int count) {
    printf("\n--- Wireless Network Scanner ---\n");
    printf("| %-32s | %-17s | %-15s |\n", "SSID", "BSSID", "Signal Strength");
    printf("+--------------------------------+-----------------+-----------------+\n");

    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-17s | %-15d dBm |\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
        printf("+--------------------------------+-----------------+-----------------+\n");
    }
}

// Main function
int main() {
    Network networks[100]; // Array to hold detected networks
    int network_count = 0; // Count of detected networks

    printf("Initiating Wireless Network Scanner...\n");
    sleep(2); // Simulate a delay

    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    printf("Scanning Complete! Total Networks Found: %d\n", network_count);
    return 0;
}