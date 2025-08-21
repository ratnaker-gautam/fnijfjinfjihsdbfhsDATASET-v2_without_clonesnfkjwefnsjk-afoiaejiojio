//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: secure
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <string.h>
#include <stdlib.h>

#define SNAP_LEN 1518 // Max bytes to capture per packet

// Packet handler that is called by pcap for each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_hdr = (struct ip *)(packet + 14); // Assuming Ethernet header is 14 bytes
    char src_ip[INET_ADDRSTRLEN];  // Buffer for source IP
    char dest_ip[INET_ADDRSTRLEN]; // Buffer for destination IP

    // Convert IP addresses from binary to text form
    inet_ntop(AF_INET, &(ip_hdr->ip_src), src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &(ip_hdr->ip_dst), dest_ip, sizeof(dest_ip));

    printf("Packet captured: %s -> %s\n", src_ip, dest_ip);
}

int main(int argc, char *argv[]) {
    char *dev; // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // Packet capture handle

    // Check for command line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Use the specified device
    dev = argv[1];

    // Open the capture interface
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Set a filter to capture only UDP packets
    struct bpf_program fp;
    char filter_exp[] = "udp";
    
    if (pcap_compile(handle, &fp, filter_exp, 0, NULL) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Start capturing packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp); // Free the compiled filter
    pcap_close(handle); // Close the packet capture handle
    return 0;
}