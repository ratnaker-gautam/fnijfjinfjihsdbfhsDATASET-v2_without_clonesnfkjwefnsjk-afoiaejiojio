//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <net/ethernet.h>
#include <netinet/tcp.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <netinet/udp.h>

#define MAX_PKT_SIZE 1024

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *ether_header = (struct ether_header *) packet;
    struct iphdr *ip_header = (struct iphdr *) (packet + sizeof(struct ether_header));
    struct tcphdr *tcp_header = (struct tcphdr *) (packet + sizeof(struct ether_header) + sizeof(struct iphdr));
    struct udphdr *udp_header = (struct udphdr *) (packet + sizeof(struct ether_header) + sizeof(struct iphdr));

    if (ntohs(ether_header->ether_type) == ETHERTYPE_IP) {
        if (ip_header->protocol == IPPROTO_TCP) {
            printf("TCP Packet:\n");
            printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_header->saddr));
            printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_header->daddr));
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
        } else if (ip_header->protocol == IPPROTO_UDP) {
            printf("UDP Packet:\n");
            printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_header->saddr));
            printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *) &ip_header->daddr));
            printf("Source Port: %d\n", ntohs(udp_header->source));
            printf("Destination Port: %d\n", ntohs(udp_header->dest));
        }
    }
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumper;

    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    dumper = pcap_dump_open(handle, "output.pcap");
    if (dumper == NULL) {
        fprintf(stderr, "Error opening dump file: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}