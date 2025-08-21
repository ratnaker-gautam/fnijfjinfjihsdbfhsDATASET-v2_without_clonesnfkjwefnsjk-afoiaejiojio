//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <string.h>
#include <time.h>

#define MAXBYTES2CAPTURE 2048
#define SIZE_ETHERNET 14

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header;
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Ethernet header
    eth_header = (struct ether_header *) packet;
    printf("Ethernet Frame:\n");
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *) eth_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *) eth_header->ether_dhost));

    // IP header
    ip_header = (struct ip *)(packet + SIZE_ETHERNET);
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

    printf("IP Packet:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
    
    // Transport layer protocol
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
        printf("TCP Segment:\n");
        printf("Source Port: %d\n", ntohs(tcp_header->source));
        printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
        printf("UDP Segment:\n");
        printf("Source Port: %d\n", ntohs(udp_header->source));
        printf("Destination Port: %d\n", ntohs(udp_header->dest));
    } else {
        printf("Other Protocol: %d\n", ip_header->ip_p);
    }

    printf("Packet Length: %d bytes\n", header->len);
    printf("-------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev = NULL;            // Network device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;             // Session handle

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    dev = argv[1];
    
    // Open the capture interface
    handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Capture packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the session
    pcap_close(handle);
    return 0;
}