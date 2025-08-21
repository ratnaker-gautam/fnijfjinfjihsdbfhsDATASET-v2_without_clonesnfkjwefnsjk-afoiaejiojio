//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <net/ethernet.h>

#define MAXBYTES 1500

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct ip6_hdr *ip6_header;
    struct ether_header *eth_header;
    
    eth_header = (struct ether_header *)packet;

    // Check if it is an IPv4 packet
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        ip_header = (struct ip *)(packet + sizeof(struct ether_header));
        char source_ip[INET_ADDRSTRLEN];
        char dest_ip[INET_ADDRSTRLEN];

        inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);
        printf("IPv4 Packet: Source = %s, Destination = %s\n", source_ip, dest_ip);
    }
    // Check if it is an IPv6 packet
    else if (ntohs(eth_header->ether_type) == ETHERTYPE_IPV6) {
        ip6_header = (struct ip6_hdr *)(packet + sizeof(struct ether_header));
        char source_ip[INET6_ADDRSTRLEN];
        char dest_ip[INET6_ADDRSTRLEN];

        inet_ntop(AF_INET6, &(ip6_header->ip6_src), source_ip, INET6_ADDRSTRLEN);
        inet_ntop(AF_INET6, &(ip6_header->ip6_dst), dest_ip, INET6_ADDRSTRLEN);
        printf("IPv6 Packet: Source = %s, Destination = %s\n", source_ip, dest_ip);
    }
}

int main(int argc, char *argv[]) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the specified interface for packet capturing
    handle = pcap_open_live(argv[1], MAXBYTES, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", argv[1], errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter to capture only IPv4 and IPv6 packets
    struct bpf_program fp;
    char filter_exp[] = "ip or ip6";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    pcap_freecode(&fp);

    // Capture packets
    printf("Starting packet capture on %s...\n", argv[1]);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}