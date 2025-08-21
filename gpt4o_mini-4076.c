//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <unistd.h>

#define BUFFER_SIZE 2048
#define ETHER_TYPE_OFFSET 12
#define IP_PROTOCOL_OFFSET 9
#define IP_HEADER_SIZE(ip) ((ip)->ip_hl * 4)

// Function to analyze and print packet details
void process_packet(const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header = (struct ether_header *) packet;
    const struct ip *ip_header;
    const struct tcphdr *tcp_header;
    const struct udphdr *udp_header;
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Skip Ethernet header (14 bytes)
    packet += 14;

    // Process IP header
    ip_header = (struct ip *) packet;
    inet_ntop(AF_INET, &ip_header->ip_src, source_ip, sizeof(source_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

    printf("Packet captured: \n");
    printf("Source IP: %s\n", source_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_header->ip_p);

    switch(ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *) (packet + IP_HEADER_SIZE(ip_header));
            printf("TCP Source Port: %d\n", ntohs(tcp_header->source));
            printf("TCP Destination Port: %d\n", ntohs(tcp_header->dest));
            printf("TCP Sequence Number: %u\n", ntohl(tcp_header->seq));
            printf("TCP Acknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));
            break;

        case IPPROTO_UDP:
            udp_header = (struct udphdr *) (packet + IP_HEADER_SIZE(ip_header));
            printf("UDP Source Port: %d\n", ntohs(udp_header->source));
            printf("UDP Destination Port: %d\n", ntohs(udp_header->dest));
            break;

        default:
            printf("Unknown Protocol: %d\n", ip_header->ip_p);
            break;
    }
    
    printf("\n");
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Call process_packet to analyze the captured packet
    process_packet(header, packet);
}

int main(int argc, char *argv[]) {
    char *dev;                      // Device name to capture packets
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;                // Packet capture handle
    struct bpf_program fp;         // Compiled filter program
    char filter_exp[] = "ip";      // Filter expression

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];
    
    // Open the device for packet capture in promiscuous mode
    handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile and set the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start packet capturing
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);

    return EXIT_SUCCESS;
}