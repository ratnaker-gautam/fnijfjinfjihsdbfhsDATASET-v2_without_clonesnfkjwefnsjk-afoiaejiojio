//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <errno.h>
#include <pcap.h>
#include <time.h>

#define BUFFER_SIZE 65536  // Maximum size of the packet
#define ETHER_TYPE 0x0800 // Ethernet type for IP

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header;
    const struct ip *ip_header;
    const struct tcphdr *tcp_header;
    const struct udphdr *udp_header;
    char src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN];

    // Allocate the Ethernet header from the packet
    eth_header = (struct ether_header *) packet;
    
    // Ensure it's an IP packet
    if (ntohs(eth_header->ether_type) != ETHER_TYPE) {
        return;
    }

    // Allocate the IP header
    ip_header = (struct ip *) (packet + sizeof(struct ether_header));

    // Convert IP addresses to strings
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, INET_ADDRSTRLEN);
    
    // Print IP packt information
    printf("Packet Captured:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
    
    // Check if the packet is TCP or UDP
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
        printf("TCP Packet: Source Port: %d, Destination Port: %d\n",
               ntohs(tcp_header->source), ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
        printf("UDP Packet: Source Port: %d, Destination Port: %d\n",
               ntohs(udp_header->source), ntohs(udp_header->dest));
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev;                // Device to capture packets
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;          // Handle for packet capture

    // Find the capture device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open the device for capturing packets with the appropriate settings
    handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start capturing packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the capture handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}