//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>

// Function prototype for packet processing
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

// Main function to set up packet capturing
int main(int argc, char **argv) {
    char *device; // Device to capture packets
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // Session handle

    // Check for command line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    device = argv[1];

    // Open the device for capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Unable to open the device %s: %s\n", device, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Starting to capture packets on %s...\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session (this line will not be reached, but is good practice)
    pcap_close(handle);
    return EXIT_SUCCESS;
}

// Callback function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;

    // Process only IP packets (Ethernet II with IP)
    ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes

    // Print details of the captured packet
    printf("Captured packet: \n");
    printf(" Packet Length: %d bytes\n", header->len);
    printf(" Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf(" Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf(" IP Protocol: %d\n", ip_header->ip_p);
    printf("----------------------------------------------------------\n");

    // Optionally, add more analysis based on the protocol type
    switch(ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("TCP Packet\n");
            break;
        case IPPROTO_UDP:
            printf("UDP Packet\n");
            break;
        case IPPROTO_ICMP:
            printf("ICMP Packet\n");
            break;
        default:
            printf("Other Protocol\n");
            break;
    }
}