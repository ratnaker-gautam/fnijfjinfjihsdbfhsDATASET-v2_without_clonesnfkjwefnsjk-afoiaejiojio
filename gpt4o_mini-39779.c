//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAXBYTES2CAPTURE 2048

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    
    ip_header = (struct ip *)(packet + 14); // size of Ethernet header

    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("Captured packet: \n");
    printf("Source: %s\n", src_ip);
    printf("Destination: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_header->ip_p);

    // Print specific info for TCP packets
    if(ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl << 2));
        printf("TCP Source Port: %u\n", ntohs(tcp_header->source));
        printf("TCP Destination Port: %u\n", ntohs(tcp_header->dest));
    } 
    // Print specific info for UDP packets
    else if(ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl << 2));
        printf("UDP Source Port: %u\n", ntohs(udp_header->source));
        printf("UDP Destination Port: %u\n", ntohs(udp_header->dest));
    }

    printf("\n");
}

void packet_capture(const char *dev) {
    pcap_t *capture_handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    capture_handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
    if(capture_handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    pcap_loop(capture_handle, 0, process_packet, NULL);
    
    pcap_close(capture_handle);
}

int main() {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    dev = pcap_lookupdev(errbuf);
    if(dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return 1;
    }

    printf("Listening on device: %s\n", dev);
    packet_capture(dev);
    
    return 0;
}