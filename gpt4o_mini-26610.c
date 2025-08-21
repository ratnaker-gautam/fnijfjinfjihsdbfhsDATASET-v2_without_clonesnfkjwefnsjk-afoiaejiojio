//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: happy
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ether.h>

// A dance of colors to brighten the console
#define RESET_COLOR "\033[0m"
#define RED_COLOR "\033[31m"
#define GREEN_COLOR "\033[32m"
#define YELLOW_COLOR "\033[33m"
#define BLUE_COLOR "\033[34m"

// Function to process each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header;
    const struct ip *ip_header;

    eth_header = (struct ether_header *)packet;

    // Print Ethernet information
    printf(GREEN_COLOR "Captured an Ethernet packet:\n" RESET_COLOR);
    printf(BLUE_COLOR "Source MAC: %s\n", ether_ntoa((struct ether_addr *)&eth_header->ether_shost));
    printf(BLUE_COLOR "Destination MAC: %s\n", ether_ntoa((struct ether_addr *)&eth_header->ether_dhost));
    
    // Check if the packet has IP header
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        ip_header = (struct ip *)(packet + sizeof(struct ether_header));
        printf(YELLOW_COLOR "Captured an IP packet:\n" RESET_COLOR);
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        printf("Protocol: %d\n", ip_header->ip_p);
        printf("Total Length: %d\n", ntohs(ip_header->ip_len));
    } else {
        printf(RED_COLOR "This packet is not an IP packet. Skipping...\n" RESET_COLOR);
    }

    printf("Payload length: %d bytes\n", header->len - sizeof(struct ether_header));
    printf("------------------------------\n");
}

// Main function to set up the packet capture
int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Find a device to capture from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, RED_COLOR "Couldn't find a device: %s\n" RESET_COLOR, errbuf);
        return 1;
    }
    
    printf(GREEN_COLOR "Using device: %s\n" RESET_COLOR, dev);

    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, RED_COLOR "Couldn't open device %s: %s\n" RESET_COLOR, dev, errbuf);
        return 2;
    }

    printf(GREEN_COLOR "Capturing packets... Press Ctrl+C to stop.\n" RESET_COLOR);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    printf(GREEN_COLOR "Packet capturing finished, goodbye! 🎉\n" RESET_COLOR);
    return 0;
}