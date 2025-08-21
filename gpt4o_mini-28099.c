//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <arpa/inet.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct ip6_hdr *ip6_header;
    int ip_header_len;
    
    const int ether_header_length = 14; // Ethernet header length
    const int ipv4_protocol = 0x0800; // IP Protocol Type
    const int ipv6_protocol = 0x86DD; // IPv6 Protocol Type

    // Print packet length
    printf("Packet length: %d bytes\n", header->len);
    
    // Examine the Ethernet header
    int protocol_type = (packet[12] << 8) + packet[13];

    if (protocol_type == ipv4_protocol) {
        // Handle IPv4 packets
        ip_header = (struct ip *)(packet + ether_header_length);
        ip_header_len = ip_header->ip_hl * 4;

        char source_ip[INET_ADDRSTRLEN];
        char dest_ip[INET_ADDRSTRLEN];

        inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

        printf("IPv4 Packet:\n");
        printf("  Source IP: %s\n", source_ip);
        printf("  Destination IP: %s\n", dest_ip);
        printf("  Header Length: %d bytes\n", ip_header_len);
        printf("  Protocol: %d\n", ip_header->ip_p);
    } else if (protocol_type == ipv6_protocol) {
        // Handle IPv6 packets
        ip6_header = (struct ip6_hdr *)(packet + ether_header_length);

        char source_ip[INET6_ADDRSTRLEN];
        char dest_ip[INET6_ADDRSTRLEN];

        inet_ntop(AF_INET6, &(ip6_header->ip6_src), source_ip, INET6_ADDRSTRLEN);
        inet_ntop(AF_INET6, &(ip6_header->ip6_dst), dest_ip, INET6_ADDRSTRLEN);

        printf("IPv6 Packet:\n");
        printf("  Source IP: %s\n", source_ip);
        printf("  Destination IP: %s\n", dest_ip);
        printf("  Next Header: %d\n", ip6_header->ip6_nxt);
    } else {
        printf("Unknown Protocol Type: %04x\n", protocol_type);
    }

    printf("---------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capture
    handle = pcap_open_live(interface, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", interface);

    // Capture packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}