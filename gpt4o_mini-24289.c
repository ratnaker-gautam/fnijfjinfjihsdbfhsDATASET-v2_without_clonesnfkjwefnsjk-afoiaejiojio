//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    char *dev;                  // Network device
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer for pcap
    pcap_t *handle;            // Packet capture handle

    // Check for the right amount of command-line arguments
    if (argc != 2) {
        printf("Usage: %s <network_interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];

    // Open the device for live packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Start the packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header; // IP header pointer
    char src_ip[INET_ADDRSTRLEN]; // Source IP buffer
    char dst_ip[INET_ADDRSTRLEN]; // Destination IP buffer

    // Point to the IP header
    ip_header = (struct ip*)(packet + 14); // Skip Ethernet header (14 bytes)

    // Convert addresses from binary to text format
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, INET_ADDRSTRLEN);

    // Print source and destination IP addresses
    printf("Captured Packet:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Packet Length: %d bytes\n", header->len);
    printf("Timestamp: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("\n---------------------------------\n");

    return;
}