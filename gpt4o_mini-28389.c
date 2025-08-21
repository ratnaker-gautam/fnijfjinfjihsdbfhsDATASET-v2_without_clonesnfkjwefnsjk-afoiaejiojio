//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: puzzling
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <ctype.h>

#define SNAP_LEN 1518  // Max bytes laptop can capture
#define SIZE_ETHERNET 14 // Ethernet header size

// Ethernet header structure
struct ethernet_header {
    u_char  ether_dhost[6];  // Destination host address
    u_char  ether_shost[6];  // Source host address
    u_short ether_type;       // IP? ARP? RARP? etc
};

// Function prototypes
void packet_handler(u_char *, const struct pcap_pkthdr *, const u_char *);
char *ethertype_to_string(u_short ethertype);
void print_packet_info(const u_char *packet, struct pcap_pkthdr header);
void print_ethernet_header(const struct ethernet_header *eth_header);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; // Network interface
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the network interface for packet capture
    pcap_t *handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Start packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the capture handle after finishing
    pcap_close(handle);
    return 0;
}

// Callback function that will be called for each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(packet, *header);
}

// Function to convert ethernet type to a human-readable string
char *ethertype_to_string(u_short ethertype) {
    switch (ntohs(ethertype)) {
        case 0x0800: return "IPv4";
        case 0x0806: return "ARP";
        case 0x86DD: return "IPv6";
        default: return "Unknown";
    }
}

// Function to print packet information
void print_packet_info(const u_char *packet, struct pcap_pkthdr header) {
    struct ethernet_header *eth_header = (struct ethernet_header *)(packet);

    // Print Ethernet header info
    printf("Packet captured: %d bytes\n", header.len);
    print_ethernet_header(eth_header);
}

// Helper function to print Ethernet header details
void print_ethernet_header(const struct ethernet_header *eth_header) {
    printf("Source MAC: ");
    for (int i = 0; i < 6; i++) {
        printf("%02x", eth_header->ether_shost[i]);
        if (i < 5) printf(":");
    }

    printf("\nDestination MAC: ");
    for (int i = 0; i < 6; i++) {
        printf("%02x", eth_header->ether_dhost[i]);
        if (i < 5) printf(":");
    }
    
    printf("\nEtherType: %s\n", ethertype_to_string(eth_header->ether_type));
    printf("--------------------------------------------------\n");
}