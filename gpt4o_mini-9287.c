//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAX_SSID_LEN 32
#define MAX_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
    char mac_address[18]; // Formatted as XX:XX:XX:XX:XX:XX
} Network;

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void scan_networks(Network *networks, int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    *count = 0;
    
    // Execute the 'iwlist' command to scan for wireless networks
    fp = popen("sudo iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        error_exit("Failed to run command");
    }

    // Read the output of the command line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:") != NULL) {
            // Extract SSID from the line
            sscanf(strstr(buffer, "ESSID:") + 7, "%[^\"]", networks[*count].ssid);
        }

        if (strstr(buffer, "Signal level=") != NULL) {
            // Extract signal strength
            sscanf(strstr(buffer, "Signal level=") + 14, "%d", &networks[*count].signal_strength);
        }

        if (strstr(buffer, "Address:") != NULL) {
            // Extract MAC address
            sscanf(buffer + 8, "%s", networks[*count].mac_address);
        }

        if (strlen(networks[*count].ssid) > 0 &&
            strlen(networks[*count].mac_address) > 0) {
            (*count)++;
            if (*count >= MAX_NETWORKS) break;
        }
    }

    pclose(fp);
}

void print_networks(Network *networks, int count) {
    printf("\nFound %d networks:\n", count);
    printf("%-30s %-18s %-15s\n", "SSID", "MAC Address", "Signal Strength");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-30s %-18s %-15d dBm\n", networks[i].ssid, networks[i].mac_address, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    printf("Commencing the great wireless network hunt...\n");
    sleep(1); // Adding a little suspense.

    scan_networks(networks, &network_count);
    
    if (network_count == 0) {
        printf("Alas! No networks detected within this realm.\n");
    } else {
        print_networks(networks, network_count);
    }
    
    printf("\nQuest complete! Endeavor forth with the knowledge gleaned.\n");
    return 0;
}