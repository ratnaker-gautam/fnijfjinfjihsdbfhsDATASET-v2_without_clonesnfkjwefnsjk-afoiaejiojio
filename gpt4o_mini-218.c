//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: shocked
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>

#define SNAP_LEN 1518 // max number of bytes to capture
#define SIZE_ETHERNET 14
#define IPV4_PROTOCOL 0x0800

// structure to hold Ethernet header
struct ethernet_header {
    u_char dest_mac[6];
    u_char src_mac[6];
    u_short ether_type;
};

// Function to process packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethernet_header *eth_header = (struct ethernet_header *) packet;
    
    // Check if this is an IP packet
    if (ntohs(eth_header->ether_type) != IPV4_PROTOCOL) {
        printf("Not an IP packet, skipping...\n");
        return;
    }

    // Jump to the IP header
    struct ip *ip_header = (struct ip *) (packet + SIZE_ETHERNET);
    printf("Captured Packet:\n");
    printf("    Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("    Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    
    // Check if the protocol is TCP or UDP
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("    Protocol: TCP\n");
            break;
        case IPPROTO_UDP:
            printf("    Protocol: UDP\n");
            break;
        default:
            printf("    Protocol: Other\n");
            break;
    }
    printf("****** Packet processed ******\n\n");
}

// Main function to set up packet capture
int main(int argc, char *argv[]) {
    char *dev; // network device
    char errbuf[PCAP_ERRBUF_SIZE]; // error buffer
    pcap_t *handle; // packet capture handle

    // Get network device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Unable to find the device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    pcap_loop(handle, 10, packet_handler, NULL); // Capture 10 packets

    // Close the device
    pcap_close(handle);
    printf("Packet capture complete.\n");
    return EXIT_SUCCESS;
}