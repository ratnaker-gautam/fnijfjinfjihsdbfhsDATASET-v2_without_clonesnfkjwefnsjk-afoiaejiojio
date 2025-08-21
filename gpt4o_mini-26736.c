//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

#define BUF_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    char src_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];

    // Skip Ethernet header
    ip_header = (struct ip *)(packet + 14); // Assuming Ethernet header is 14 bytes

    // Convert IP addresses from binary to string
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("Packet captured: \n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: ");

    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("TCP\n");
            printf("Source port: %d\n", ntohs(tcp_header->source));
            printf("Destination port: %d\n", ntohs(tcp_header->dest));
            break;
        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("UDP\n");
            printf("Source port: %d\n", ntohs(udp_header->source));
            printf("Destination port: %d\n", ntohs(udp_header->dest));
            break;
        case IPPROTO_ICMP:
            printf("ICMP\n");
            break;
        default:
            printf("Other (Protocol number: %d)\n", ip_header->ip_p);
            break;
    }

    printf("-----------------------------------------------------\n");
}

void start_capture(char *device) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the interface for packet capturing
    handle = pcap_open_live(device, BUF_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *device = argv[1];
    printf("Starting packet capture on interface: %s\n", device);
    
    start_capture(device);
    
    return EXIT_SUCCESS;
}