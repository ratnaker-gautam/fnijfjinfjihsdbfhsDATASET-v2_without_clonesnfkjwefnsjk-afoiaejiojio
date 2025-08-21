//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <ctype.h>
#include <signal.h>
#include <unistd.h>

#define MAX_SSID_LEN 32
#define SNAP_LEN 2048
#define WLAN_TYPE_MGMT 0
#define WLAN_MGMT_PROBE_REQ 4

// Structure to hold detected WiFi Networks
typedef struct {
    char ssid[MAX_SSID_LEN + 1];
    char bssid[18];
    int signal_strength;
} wifi_network;

// Function to handle CTRL+C signal
void handle_exit(int signal) {
    printf("\nExiting WiFi Scanner...\n");
    exit(0);
}

// Function to print the discovered networks
void print_networks(wifi_network *networks, int count) {
    printf("\nDiscovered Networks:\n");
    printf("----------------------------------------\n");
    printf("%-20s %-20s %s\n", "SSID", "BSSID", "Signal Strength (dBm)");
    printf("----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-20s %d\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
    printf("----------------------------------------\n");
}

// Function to process packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    static wifi_network networks[100];
    static int count = 0;

    // Check for management frame
    if (packet[0] == WLAN_TYPE_MGMT && packet[1] == WLAN_MGMT_PROBE_REQ) {
        // Retrieve BSSID from the packet
        char bssid[18];
        snprintf(bssid, sizeof(bssid), "%02x:%02x:%02x:%02x:%02x:%02x", packet[10], packet[11], packet[12], packet[13], packet[14], packet[15]);

        // Get SSID (check for tagged parameters)
        const u_char *ssid_ptr = packet + 37;  // Default position for SSID after the MAC headers
        int ssid_len = *ssid_ptr;

        // Ensure the length does not exceed predefined max length
        if (ssid_len > 0 && ssid_len <= MAX_SSID_LEN) {
            strncpy(networks[count].ssid, (const char *)(ssid_ptr + 1), ssid_len);
            networks[count].ssid[ssid_len] = '\0'; // null terminate SSID
            strncpy(networks[count].bssid, bssid, sizeof(networks[count].bssid));

            // Get signal strength
            networks[count].signal_strength = packet[31] - 256; // assuming the signal is in the 31st byte

            count++;
            if (count < 100) {
                print_networks(networks, count);
            }
        }
    }
}

int main() {
    signal(SIGINT, handle_exit);

    char *device = pcap_lookupdev(NULL);
    if (device == NULL) {
        perror("Device not found");
        return EXIT_FAILURE;
    }
    
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return EXIT_FAILURE;
    }

    printf("WiFi Scanner started on device: %s\n", device);
    printf("Press Ctrl+C to stop scanning.\n");

    // Start sniffing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle);
    return EXIT_SUCCESS;
}