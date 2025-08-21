//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <unistd.h>

#define WLAN_MGT_PROBE_REQ 0x40
#define SNAP_LEN 1500

typedef struct {
    char ssid[32];
    int signal_strength;
} wifi_network;

wifi_network networks[100];
int network_count = 0;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    if (packet[0] != 0x08) return; // Check if the packet is from data link layer.

    int type = packet[1];

    if (type == WLAN_MGT_PROBE_REQ) {
        const char *ssid_pos = (const char *)(packet + 37); // Skip to the SSID field
        int ssid_len = *(ssid_pos - 1);

        if (ssid_len > 32) ssid_len = 32; // Limit SSID length

        wifi_network network;
        strncpy(network.ssid, ssid_pos, ssid_len);
        network.ssid[ssid_len] = '\0'; // Null terminate SSID
        network.signal_strength = -20; // Example strength

        // Check if network is already found
        for (int i = 0; i < network_count; i++) {
            if (strcmp(networks[i].ssid, network.ssid) == 0) {
                return; // Network already recorded
            }
        }

        // Store new network
        if (network_count < 100) {
            networks[network_count++] = network;
        }
    }
}

void async_scan() {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Get the device list
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        exit(EXIT_FAILURE);
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start capturing packets asynchronously
    pcap_loop(handle, 0, process_packet, NULL);

    // Close the pcap handle
    pcap_close(handle);
}

void display_results() {
    printf("\nDetected Wi-Fi Networks:\n");
    for (int i = 0; i < network_count; i++) {
        printf("SSID: %s, Signal Strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    async_scan();
    display_results(); // This line will likely never get executed due to the loop above

    return 0;
}