//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518
#define SIZE_ETHERNET 14

// Ethernet header
struct ethernet_header {
    uint8_t dest_mac[6];
    uint8_t src_mac[6];
    uint16_t ether_type;
};

// Function to print MAC address
void print_mac_address(uint8_t *mac) {
    printf("%02x:%02x:%02x:%02x:%02x:%02x ", 
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ethernet_header *eth_header;
    
    eth_header = (struct ethernet_header*)(packet);

    printf("Captured Packet:\n");
    printf("Source MAC: ");
    print_mac_address(eth_header->src_mac);
    printf("Destination MAC: ");
    print_mac_address(eth_header->dest_mac);
    printf("Ether Type: 0x%04x\n", ntohs(eth_header->ether_type));
    printf("Packet Length: %d bytes\n\n", header->len);
}

// Main function
int main(int argc, char *argv[]) {
    char *dev;                 // Device to be used
    char errbuf[PCAP_ERRBUF_SIZE];  // Error buffer
    pcap_t *handle;           // Packet capture handle
    struct bpf_program fp;    // Compiled filter program
    char filter_exp[] = "ip"; // Filter expression
    bpf_u_int32 net;          // IP of the network
    bpf_u_int32 mask;         // Subnet mask

    // Check for device argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    // Get network parameters
    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Couldn't get netmask for device %s: %s\n", dev, errbuf);
        net = 0;
        mask = 0;
    }

    // Open the capture interface
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Start capturing packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the handle
    pcap_freecode(&fp);
    pcap_close(handle);
    
    return 0;
}