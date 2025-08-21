//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <string.h>

// Callback function for packet capture
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct udphdr *udp_header;
    size_t ip_header_length;

    // Get the IP header part of the packet
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    ip_header_length = ip_header->ip_hl * 4;

    // Check if it's a UDP packet
    if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + 14 + ip_header_length);
        
        // Print details
        printf("UDP Packet:\n");
        printf("    Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("    Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        printf("    Source Port: %d\n", ntohs(udp_header->source));
        printf("    Destination Port: %d\n", ntohs(udp_header->dest));
        printf("    Length: %d\n", ntohs(udp_header->len));
        printf("\n");
    }
}

// Main program
int main(int argc, char *argv[]) {
    char *device;
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Check for command line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    device = argv[1];

    // Open the network device for capturing packets
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", device, error_buffer);
        return 2;
    }

    printf("Starting packet capture on %s...\n", device);

    // Start the packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
    return 0;
}