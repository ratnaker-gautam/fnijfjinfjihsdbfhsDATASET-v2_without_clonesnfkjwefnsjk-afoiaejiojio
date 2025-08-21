//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SNAP_LEN 1518

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header;
    char src_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];

    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)

    // Convert IP addresses from binary to text
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

    // Print packet details
    printf("Packet Length: %d bytes\n", header->len);
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n\n", dest_ip);
}

void capture_packets(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the capture interface
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Close the handle
    pcap_close(handle);    
}

int main(int argc, char *argv[]) {
    // Check if a device argument is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Capture packets on the specified device
    capture_packets(argv[1]);

    return 0;
}