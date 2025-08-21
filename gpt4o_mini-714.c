//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>
#include <ctype.h>

#define MAX_SSID_LENGTH 32

// Structure to hold network information
typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} WifiNetwork;

// Function to check if SSID is printable
int is_printable(const char *ssid) {
    for (int i = 0; i < strlen(ssid); i++) {
        if (!isprint(ssid[i])) {
            return 0; // not printable
        }
    }
    return 1; // all printable
}

// Callback function for packet capture
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const u_char *mac_header = packet + 10; // Skip Ethernet header
    const u_char *wifi_header = mac_header + 24; // Skip the WiFi header

    // Extract signal strength (RSSI)
    int signal_strength = (int)(*wifi_header);

    // Extract SSID
    const u_char *ssid_ptr = wifi_header + 36; // Skip the fixed fields
    int ssid_length = *(ssid_ptr - 1); // SSID length is stored before SSID
    
    // Check for valid SSID length
    if (ssid_length > 0 && ssid_length < MAX_SSID_LENGTH && is_printable((const char *)ssid_ptr)) {
        WifiNetwork network;
        strncpy(network.ssid, (const char *)ssid_ptr, ssid_length);
        network.ssid[ssid_length] = '\0'; // Null terminate the SSID
        network.signal_strength = signal_strength;

        printf("Found SSID: %s, Signal Strength: %d dBm\n", network.ssid, network.signal_strength);
    }
}

int main(int argc, char **argv) {
    char *dev; // Device to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE];

    // Find a suitable device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open the device for capturing packets
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Starting packet capture on device: %s\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the handle and clean up
    pcap_close(handle);
    return EXIT_SUCCESS;
}