//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: puzzling
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518 // Maximum bytes to capture
#define SIZE_ETHERNET 14
#define ETHER_TYPE_IP 0x0800

// Structuring the puzzle: Ethernet header
struct ethernet_header {
    u_char dest[6]; // Destination MAC address
    u_char src[6];  // Source MAC address
    u_short proto;  // Ethernet protocol type
};

// Structuring the puzzle: IP header
struct ip_header {
    u_char ip_vhl; // Version << 4 | Header length >> 2
    u_char tos;    // Type of service
    u_short len;   // Total length
    u_short id;    // Identification
    u_short frag_off; // Fragment offset field
    u_char ttl;    // Time to live
    u_char proto;  // Protocol
    u_short check; // Checksum
    struct in_addr src; // Source IP address
    struct in_addr dst; // Destination IP address
};

// The wondrous world of packet capturing begins
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethernet_header *ethernet;
    struct ip_header *ip;
    
    ethernet = (struct ethernet_header*)(packet);
    
    // Show what we've captured
    printf("Captured a packet! 🎉\n");
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           ethernet->dest[0], ethernet->dest[1], ethernet->dest[2],
           ethernet->dest[3], ethernet->dest[4], ethernet->dest[5]);
    
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           ethernet->src[0], ethernet->src[1], ethernet->src[2],
           ethernet->src[3], ethernet->src[4], ethernet->src[5]);
    
    // Dive into the mystical world of IP packets
    if (ntohs(ethernet->proto) == ETHER_TYPE_IP) {
        ip = (struct ip_header*)(packet + SIZE_ETHERNET);
        printf("Source IP: %s\n", inet_ntoa(ip->src));
        printf("Destination IP: %s\n", inet_ntoa(ip->dst));
        printf("Protocol: %u\n\n", ip->proto);
    }
} 

// The magical moment: the starting point
int main(int argc, char **argv) {
    char *dev; // Device to sniff packets from
    char errbuf[PCAP_ERRBUF_SIZE]; // Holds error messages
    pcap_t *handle; // Packet capture handle

    // Where will our adventure begin?
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    // Join the pcap circle of wonders
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // The grand capturing ceremony
    printf("Starting packet capture on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Closing the mysterious door
    pcap_close(handle);
    printf("Capture finished. Closing the curtain. 🎭\n");
    return EXIT_SUCCESS;
}