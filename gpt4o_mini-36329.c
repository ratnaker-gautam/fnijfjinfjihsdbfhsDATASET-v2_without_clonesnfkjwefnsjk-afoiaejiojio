//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/wireless.h>
#include <netinet/ip.h>
#include <ifaddrs.h>
#include <signal.h>

#define MAX_NETWORKS 50
#define INTERFACE "wlan0"  // Change this to your appropriate interface

typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength;
} Network;

Network networks[MAX_NETWORKS];
int network_count = 0;

// Function to print the networks
void printNetworks() {
    printf("\nFound Wireless Networks:\n");
    printf("%-20s %-20s %-15s\n", "BSSID", "SSID", "Signal Strength");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-20s %-20s %-15d dBm\n", networks[i].bssid, networks[i].ssid, networks[i].signal_strength);
    }
}

// Function to execute iwlist command and populate networks
void scanNetworks() {
    FILE *fp;
    char path[1035];
    char ssid[32]; 
    char bssid[18];
    int signal_strength;

    // Execute the command to scan networks
    char command[50];
    snprintf(command, sizeof(command), "sudo iwlist %s scan | grep -E 'Cell|ESSID|Quality'", INTERFACE);
    fp = popen(command, "r");

    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    // Read the output of the command line by line
    while (fgets(path, sizeof(path)-1, fp) != NULL) {
        if (strstr(path, "Cell")) {
            if (network_count >= MAX_NETWORKS) break;
            sscanf(path, " Cell %*d - Address: %17s", bssid);
            strcpy(networks[network_count].bssid, bssid);
        }
        if (strstr(path, "ESSID")) {
            sscanf(path, "                    ESSID:\"%31[^\"]\"", ssid);
            strcpy(networks[network_count].ssid, ssid);
        }
        if (strstr(path, "Quality")) {
            sscanf(path, "                  Quality=%d/", &signal_strength);
            networks[network_count].signal_strength = signal_strength - 100; // convert to dBm
            network_count++;
        }
    }

    pclose(fp);
}

// Signal handler for cleanup if necessary
void handleSignal(int sig) {
    printf("\nCaught signal %d. Exiting... Bye!\n", sig);
    exit(0);
}

// Main function to execute the network scanner
int main() {
    signal(SIGINT, handleSignal); // Handle Ctrl+C gracefully

    printf("🔍 Starting Wireless Network Scanner...\n");

    while (1) {
        network_count = 0;
        scanNetworks();

        if (network_count > 0) {
            printNetworks();
        } else {
            printf("No wireless networks found. Try again!\n");
        }
        
        // Wait for a while before the next scan
        printf("\nScanning again in 5 seconds...\n");
        sleep(5);
    }

    return 0;
}