//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <signal.h>
#include <unistd.h>

#define SNAP_LEN 1518
#define SIZE_ETHERNET 14

struct wlan_hdr {
    uint8_t frame_ctl[2];  // Frame Control
    uint8_t duration[2];   // Duration/ID
    uint8_t addr1[6];      // Destination Address
    uint8_t addr2[6];      // Source Address
    uint8_t addr3[6];      // BSSID
    uint8_t seq_ctl[2];    // Sequence Control
    uint8_t addr4[6];      // Optional address, used in WDS
};

struct network_info {
    char ssid[32];
    char bssid[18];
    int channel;
};

struct network_info networks[100];
int network_count = 0;

void handle_signal(int signal) {
    printf("\nExiting...\n");
    exit(0);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct wlan_hdr *wlan = (struct wlan_hdr *)(packet + SIZE_ETHERNET);
    
    if (wlan->frame_ctl[0] & 0x40) { // Check if it's a management frame (probe request)
        // Capture SSID (if present)
        const char *ssid = (const char *)(packet + SIZE_ETHERNET + SIZE_ETHERNET);
        
        // Extract the BSSID and Channel
        char bssid[18];
        sprintf(bssid, "%02x:%02x:%02x:%02x:%02x:%02x",
                wlan->addr2[0], wlan->addr2[1],
                wlan->addr2[2], wlan->addr2[3],
                wlan->addr2[4], wlan->addr2[5]);

        // Find the SSID length
        int ssid_len = ssid[1];
        
        struct network_info net;
        strncpy(net.ssid, ssid + 2, ssid_len);
        net.ssid[ssid_len] = '\0'; // Null terminate SSID
        strncpy(net.bssid, bssid, sizeof(net.bssid));
        net.channel = 1; // Default channel, for illustration
        
        // Add network info to the list
        networks[network_count++] = net;

        // Print discovered network
        printf("SSID: %s, BSSID: %s, Channel: %d\n", net.ssid, net.bssid, net.channel);
    }
}

void enumerate_wireless_networks(char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    pcap_loop(handle, 0, packet_handler, NULL);
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    char *device;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    signal(SIGINT, handle_signal);

    printf("Starting wireless network scanner on interface %s...\n", device);

    enumerate_wireless_networks(device);

    printf("Total networks found: %d\n", network_count);
    for (int i = 0; i < network_count; i++) {
        printf("Network %d: SSID: %s, BSSID: %s, Channel: %d\n", 
               i + 1, networks[i].ssid, networks[i].bssid, networks[i].channel);
    }
    
    return EXIT_SUCCESS;
}