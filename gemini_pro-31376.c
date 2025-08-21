//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: safe
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>
#include <net/ethernet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define PCAP_SNAPLEN 65535

void print_ethernet_header(const u_char *packet) {
    struct ether_header *eth = (struct ether_header *)packet;

    printf("Ethernet Header:\n");
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", eth->ether_shost[0], eth->ether_shost[1], eth->ether_shost[2], eth->ether_shost[3], eth->ether_shost[4], eth->ether_shost[5]);
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", eth->ether_dhost[0], eth->ether_dhost[1], eth->ether_dhost[2], eth->ether_dhost[3], eth->ether_dhost[4], eth->ether_dhost[5]);
    printf("Protocol: %04x\n", ntohs(eth->ether_type));
}

void print_ip_header(const u_char *packet) {
    struct ip *ip = (struct ip *)(packet + sizeof(struct ether_header));

    printf("IP Header:\n");
    printf("Source IP: %s\n", inet_ntoa(ip->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip->ip_dst));
    printf("Protocol: %d\n", ip->ip_p);
    printf("Header Length: %d bytes\n", ip->ip_hl * 4);
    printf("Total Length: %d bytes\n", ntohs(ip->ip_len));
}

void print_tcp_header(const u_char *packet) {
    struct tcphdr *tcp = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    printf("TCP Header:\n");
    printf("Source Port: %d\n", ntohs(tcp->source));
    printf("Destination Port: %d\n", ntohs(tcp->dest));
    printf("Sequence Number: %u\n", ntohl(tcp->seq));
    printf("Acknowledgement Number: %u\n", ntohl(tcp->ack_seq));
    printf("Header Length: %d bytes\n", tcp->th_off * 4);
    printf("Flags: %02x\n", tcp->th_flags);
}

void print_udp_header(const u_char *packet) {
    struct udphdr *udp = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    printf("UDP Header:\n");
    printf("Source Port: %d\n", ntohs(udp->source));
    printf("Destination Port: %d\n", ntohs(udp->dest));
    printf("Length: %d bytes\n", ntohs(udp->len));
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_ethernet_header(packet);

    switch (ntohs(((struct ether_header *)packet)->ether_type)) {
        case ETHERTYPE_IP:
            print_ip_header(packet);

            switch (((struct ip *)(packet + sizeof(struct ether_header)))->ip_p) {
                case IPPROTO_TCP:
                    print_tcp_header(packet);
                    break;
                case IPPROTO_UDP:
                    print_udp_header(packet);
                    break;
            }
            break;
    }

    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(argv[1], PCAP_SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_close(handle);
    return EXIT_SUCCESS;
}