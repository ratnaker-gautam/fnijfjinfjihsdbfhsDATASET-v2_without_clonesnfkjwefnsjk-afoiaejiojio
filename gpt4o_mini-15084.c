//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define SIZE_ETHERNET 14
#define ETHER_TYPE_IP 0x0800
#define MAX_PACKET_SIZE 2048

// Define the ethernet header structure
struct ethernet_header {
    u_char dest_mac[6];
    u_char src_mac[6];
    u_short ether_type;
};

// Function to capture packets
void packet_capture_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethernet_header *eth_header;
    eth_header = (struct ethernet_header *)(packet);

    // Check for IP packet
    if (ntohs(eth_header->ether_type) == ETHER_TYPE_IP) {
        printf("Captured an IP Packet:\n");
        printf("Source MAC: ");
        for(int i = 0; i < 6; ++i) {
            printf("%02x", eth_header->src_mac[i]);
            if(i < 5) printf(":");
        }
        printf("\nDestination MAC: ");
        for(int i = 0; i < 6; ++i) {
            printf("%02x", eth_header->dest_mac[i]);
            if(i < 5) printf(":");
        }
        printf("\nPacket Length: %d bytes\n", header->len);
        printf("--------------------------------\n");
    }
}

// Main function to set up the packet capture
int main(int argc, char *argv[]) {
    pcap_if_t *alldevices, *device;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Check for proper arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device_name>\n", argv[0]);
        return 1;
    }

    // Open the specified device for capturing
    handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", argv[1], errbuf);
        return 2;
    }

    printf("Listening on %s...\n", argv[1]);

    // Start capturing packets
    pcap_loop(handle, 0, packet_capture_callback, NULL);

    // Close the handle and cleanup
    pcap_close(handle);
    return 0;
}