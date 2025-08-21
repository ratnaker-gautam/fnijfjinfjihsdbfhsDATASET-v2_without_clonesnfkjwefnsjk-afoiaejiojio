//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip*)(packet + 14); // Skip Ethernet header
    u_short ip_len = ntohs(ip_header->ip_len);
    printf("Captured a packet: \n");

    printf("\tSource IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("\tDestination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("\tIP Length: %hu\n", ip_len);

    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr*)(packet + 14 + (ip_header->ip_hl * 4));
        printf("\tProtocol: TCP\n");
        printf("\tSource Port: %u\n", ntohs(tcp_header->source));
        printf("\tDestination Port: %u\n", ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr*)(packet + 14 + (ip_header->ip_hl * 4));
        printf("\tProtocol: UDP\n");
        printf("\tSource Port: %u\n", ntohs(udp_header->source));
        printf("\tDestination Port: %u\n", ntohs(udp_header->dest));
    } else {
        printf("\tProtocol: Other (%d)\n", ip_header->ip_p);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    struct bpf_program fp;
    char filter_exp[] = "ip";  // Filter for IP packets
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    printf("Listening on %s...\n", dev);
    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}