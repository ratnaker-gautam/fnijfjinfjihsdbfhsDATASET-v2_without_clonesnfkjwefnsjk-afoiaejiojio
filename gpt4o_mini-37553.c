//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>

#define SIZE_ETHERNET 14

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    char source_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];

    // Packet offset
    ip_header = (struct ip *)(packet + SIZE_ETHERNET);
    
    // Convert IP addresses to readable format
    inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Print source and destination IP address
    printf("Captured packet: Source IP = %s, Destination IP = %s\n", source_ip, dest_ip);
}

int main(int argc, char *argv[]) {
    pcap_if_t *alldevsp, *device;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Check for proper command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    
    // Open the capture interface
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
    return EXIT_SUCCESS;
}