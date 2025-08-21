//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAX_PACKET_SIZE 65536
#define FILTER_EXP "ip"

// Callback function for processing packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)(packet + 14); // Ethernet header is 14 bytes

    // Print IP Info
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip_header->saddr));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&ip_header->daddr));
    printf("Protocol: ");
    
    switch (ip_header->protocol) {
        case IPPROTO_TCP:
            printf("TCP\n");
            break;
        case IPPROTO_UDP:
            printf("UDP\n");
            break;
        case IPPROTO_ICMP:
            printf("ICMP\n");
            break;
        default:
            printf("Other\n");
            break;
    }

    // Additional info for TCP/UDP
    if (ip_header->protocol == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ihl * 4);
        printf("Source Port: %d\n", ntohs(tcp_header->source));
        printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    } else if (ip_header->protocol == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ihl * 4);
        printf("Source Port: %d\n", ntohs(udp_header->source));
        printf("Destination Port: %d\n", ntohs(udp_header->dest));
    }

    printf("\n");
}

int main() {
    char *dev;          // The device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error string
    pcap_t *handle;    // Session handle
    struct bpf_program fp;   // The compiled filter
    char filter_exp[] = FILTER_EXP;    // The filter expression
    bpf_u_int32 net;   // IP of our sniffing device

    // Find the default device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return (EXIT_FAILURE);
    }
    printf("Device: %s\n", dev);

    // Open the capture device
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return (EXIT_FAILURE);
    }

    // Compile the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return (EXIT_FAILURE);
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return (EXIT_FAILURE);
    }

    // Start capturing packets
    pcap_loop(handle, 10, packet_handler, NULL);

    // Clean up
    pcap_freecode(&fp);
    pcap_close(handle);
    
    printf("Packet capture finished.\n");
    return 0;
}