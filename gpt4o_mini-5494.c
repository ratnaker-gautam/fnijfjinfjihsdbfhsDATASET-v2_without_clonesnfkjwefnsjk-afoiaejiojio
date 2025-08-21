//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define SNAP_LEN 65535 // Maximum bytes to capture per packet

// This is the callback function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Assuming Ethernet layer of 14 bytes
    int header_size = ip_header->ip_hl * 4; // IP header length

    printf("Captured a packet:\n");
    printf("From: %s\n", inet_ntoa(ip_header->ip_src));
    printf("To: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("Protocol: ");
    
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("TCP\n");
            break;
        case IPPROTO_UDP:
            printf("UDP\n");
            break;
        default:
            printf("Other (%d)\n", ip_header->ip_p);
    }

    printf("Packet Length: %d bytes\n\n", header->len);
}

int main(int argc, char *argv[]) {
    pcap_t *handle; // Session handle
    char errbuf[PCAP_ERRBUF_SIZE]; // Error string
    char *dev; // Network device

    // If no device is provided, let's query the system for available interfaces
    if (argc != 2) {
        printf("No device specified! Let's find one...\n");
        dev = pcap_lookupdev(errbuf);
        if (dev == NULL) {
            fprintf(stderr, "Error finding device: %s\n", errbuf);
            return 1;
        }
        printf("Using device: %s\n", dev);
    } else {
        dev = argv[1]; // Use the device provided by the user
        printf("Using specified device: %s\n", dev);
    }

    // Let's open the device for capturing, setting the maximum capture length
    handle = pcap_open_live(dev, SNAP_LEN, 1, 512, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Let's get started with capturing packets. Curious minds want to know!
    printf("Starting network packet capture. Press Ctrl + C to stop...\n");

    // Here starts the interesting part! Let's capture packets!
    pcap_loop(handle, 0, packet_handler, NULL); // Infinite capture loop

    // Once we're done, let's clean up (not that we want to leave a messy network).
    pcap_close(handle);
    printf("Capture stopped. Cleaned up resources.\n");

    return 0; // Everything went swimmingly!
}