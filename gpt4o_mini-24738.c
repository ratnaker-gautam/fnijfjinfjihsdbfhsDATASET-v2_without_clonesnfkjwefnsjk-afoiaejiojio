//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/ethernet.h>
#include <linux/wireless.h>
#include <netinet/if_ether.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define MAX_NETWORKS 100
#define IFACE "wlan0"  // Change this to your wireless interface

struct WiFiNetwork {
    char ssid[32];
    int signal_strength;
};

void scan_networks(struct WiFiNetwork networks[], int *network_count) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct iwreq req;
    strncpy(req.ifr_name, IFACE, IFNAMSIZ);
    *network_count = 0;
    
    // Scan for available networks
    if (ioctl(sock, SIOCSIWSCAN, &req) != 0) {
        perror("Scanning failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    sleep(2); // Let scan complete

    memset(&req, 0, sizeof(req));
    strncpy(req.ifr_name, IFACE, IFNAMSIZ);
    if (ioctl(sock, SIOCGIWSCAN, &req) != 0) {
        perror("Getting scan results failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    struct iw_event event;
    char buffer[8192]; // Buffer for events
    struct iw_scan_req *scan_req = (struct iw_scan_req *)buffer;

    // Process events (this is a simplified approach; real implementation may differ)
    for (int i = 0; i < *network_count; i++) {
        // Assume each event is a network
        // Simulation for reading SSID and signal strength (normally parsed from events)
        snprintf(networks[i].ssid, sizeof(networks[i].ssid), "Network %d", i + 1);
        networks[i].signal_strength = rand() % 100; // Random signal strength for demo
    }

    close(sock);
}

void print_networks(struct WiFiNetwork networks[], int network_count) {
    printf("Available Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (%)");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    struct WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Starting Wi-Fi network scan...\n");
    scan_networks(networks, &network_count);
    print_networks(networks, network_count);

    return 0;
}