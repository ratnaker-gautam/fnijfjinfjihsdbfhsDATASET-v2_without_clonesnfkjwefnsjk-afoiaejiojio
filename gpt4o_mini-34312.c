//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define SNAP_LEN 1518  // max number of bytes to capture
#define SIZE_ETHERNET 14

// Ethernet header
struct ethernet_header {
    u_char  dest[6];     // Destination MAC
    u_char  source[6];   // Source MAC
    u_short proto;       // Protocol type
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Cast the packet to an ethernet header
    struct ethernet_header *eth_header = (struct ethernet_header *)packet;

    // Print out the source and destination MAC addresses
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_header->source[0], eth_header->source[1], eth_header->source[2],
           eth_header->source[3], eth_header->source[4], eth_header->source[5]);
    
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_header->dest[0], eth_header->dest[1], eth_header->dest[2],
           eth_header->dest[3], eth_header->dest[4], eth_header->dest[5]);

    printf("Protocol: %u\n", ntohs(eth_header->proto));
    printf("-----------------------------------\n");
}

void capture_packets(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Start the packet capture loop
    printf("Listening on %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    printf("Capture finished, resources released.\n");
}

int main() {
    char *dev;       // Device to listen on
    char errbuf[PCAP_ERRBUF_SIZE];

    // Find an available device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return 1;
    }

    // Capture packets on the specified device
    capture_packets(dev);

    return 0;
}