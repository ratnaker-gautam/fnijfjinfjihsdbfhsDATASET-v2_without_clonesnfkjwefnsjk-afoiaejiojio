//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: satisfied
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define ETH_ADDR_LEN 6
#define IP_ADDR_LEN 4
#define TCP_PORT_LEN 2
#define UDP_PORT_LEN 2

struct ether_header {
    unsigned char dest_mac[ETH_ADDR_LEN];
    unsigned char src_mac[ETH_ADDR_LEN];
    unsigned short ether_type;
};

struct ip_header {
    unsigned char ip_version: 4;
    unsigned char ip_header_length: 4;
    unsigned char ip_tos;
    unsigned short ip_total_length;
    unsigned short ip_identification;
    unsigned short ip_flags: 3;
    unsigned short ip_fragment_offset: 13;
    unsigned char ip_ttl;
    unsigned char ip_protocol;
    unsigned short ip_checksum;
    unsigned char ip_source_address[IP_ADDR_LEN];
    unsigned char ip_destination_address[IP_ADDR_LEN];
};

struct tcp_header {
    unsigned short tcp_source_port;
    unsigned short tcp_destination_port;
    unsigned long tcp_sequence;
    unsigned long tcp_acknowledgment;
    unsigned short tcp_header_length: 4;
    unsigned short tcp_flags: 12;
    unsigned short tcp_window;
    unsigned short tcp_checksum;
    unsigned short tcp_urgent_pointer;
};

struct udp_header {
    unsigned short udp_source_port;
    unsigned short udp_destination_port;
    unsigned short udp_length;
    unsigned short udp_checksum;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *ether_header = (struct ether_header *)packet;
    struct ip_header *ip_header = (struct ip_header *)(packet + sizeof(struct ether_header));
    struct tcp_header *tcp_header = (struct tcp_header *)(packet + sizeof(struct ether_header) + sizeof(struct ip_header));
    struct udp_header *udp_header = (struct udp_header *)(packet + sizeof(struct ether_header) + sizeof(struct ip_header));

    printf("Packet length: %d\n", header->len);

    printf("Ethernet header:\n");
    printf("\tDestination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        ether_header->dest_mac[0], ether_header->dest_mac[1], ether_header->dest_mac[2],
        ether_header->dest_mac[3], ether_header->dest_mac[4], ether_header->dest_mac[5]);
    printf("\tSource MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        ether_header->src_mac[0], ether_header->src_mac[1], ether_header->src_mac[2],
        ether_header->src_mac[3], ether_header->src_mac[4], ether_header->src_mac[5]);
    printf("\tEtherType: 0x%04x\n", ntohs(ether_header->ether_type));

    printf("IP header:\n");
    printf("\tVersion: %d\n", ip_header->ip_version);
    printf("\tHeader length: %d bytes\n", ip_header->ip_header_length * 4);
    printf("\tType of service: 0x%02x\n", ip_header->ip_tos);
    printf("\tTotal length: %d bytes\n", ntohs(ip_header->ip_total_length));
    printf("\tIdentification: 0x%04x\n", ntohs(ip_header->ip_identification));
    printf("\tFlags: 0x%02x\n", ip_header->ip_flags);
    printf("\tFragment offset: %d bytes\n", ntohs(ip_header->ip_fragment_offset) * 8);
    printf("\tTime to live: %d\n", ip_header->ip_ttl);
    printf("\tProtocol: %d\n", ip_header->ip_protocol);
    printf("\tChecksum: 0x%04x\n", ntohs(ip_header->ip_checksum));
    printf("\tSource IP: %s\n", inet_ntoa(*(struct in_addr *)ip_header->ip_source_address));
    printf("\tDestination IP: %s\n", inet_ntoa(*(struct in_addr *)ip_header->ip_destination_address));

    switch (ip_header->ip_protocol) {
        case IPPROTO_TCP:
            printf("TCP header:\n");
            printf("\tSource port: %d\n", ntohs(tcp_header->tcp_source_port));
            printf("\tDestination port: %d\n", ntohs(tcp_header->tcp_destination_port));
            printf("\tSequence number: %lu\n", ntohl(tcp_header->tcp_sequence));
            printf("\tAcknowledgment number: %lu\n", ntohl(tcp_header->tcp_acknowledgment));
            printf("\tHeader length: %d bytes\n", tcp_header->tcp_header_length * 4);
            printf("\tFlags: 0x%04x\n", ntohs(tcp_header->tcp_flags));
            printf("\tWindow size: %d bytes\n", ntohs(tcp_header->tcp_window));
            printf("\tChecksum: 0x%04x\n", ntohs(tcp_header->tcp_checksum));
            printf("\tUrgent pointer: %d bytes\n", ntohs(tcp_header->tcp_urgent_pointer));
            break;
        case IPPROTO_UDP:
            printf("UDP header:\n");
            printf("\tSource port: %d\n", ntohs(udp_header->udp_source_port));
            printf("\tDestination port: %d\n", ntohs(udp_header->udp_destination_port));
            printf("\tLength: %d bytes\n", ntohs(udp_header->udp_length));
            printf("\tChecksum: 0x%04x\n", ntohs(udp_header->udp_checksum));
            break;
        default:
            printf("Unknown protocol: %d\n", ip_header->ip_protocol);
            break;
    }

    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }

    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live: %s\n", errbuf);
        return -1;
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);

    return 0;
}