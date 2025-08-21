//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ether.h>

// Function prototype to process each captured packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

// Entry point of the program
int main(int argc, char *argv[]) {
    char *dev;                  // Device to capture packets on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;            // Packet capture handle
    
    // Retrieve the name of the device to capture from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return 1;
    }
    
    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        return 1;
    }
    
    // Start capturing packets
    pcap_loop(handle, 10, process_packet, NULL);
    
    // Close the packet capture handle
    pcap_close(handle);
    return 0;
}

// Process each captured packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header; // Ethernet header
    const struct ip *ip_header;            // IP header
    
    // Define the offset for IP header
    eth_header = (struct ether_header *)packet;
    
    // Ensure we are processing an IP packet
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        // Increment the pointer to the beginning of the IP header
        ip_header = (struct ip *)(packet + sizeof(struct ether_header));
        
        // Print out the source and destination IP addresses
        printf("Captured Packet:\n");
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        printf("Packet Length: %d bytes\n", header->len);
        printf("---------------------------------------------\n");
    }
}