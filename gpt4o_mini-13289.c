//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: lively
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;

    // Get IP header from the packet
    ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    printf("Captured a packet:\n");

    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Convert IP addresses to string format
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, sizeof(dest_ip));
    
    printf("From: %s\n", src_ip);
    printf("To: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
    
    // Check if the protocol is TCP
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        printf("TCP Packet - Source Port: %d, Dest Port: %d\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
    }
    // Check if the protocol is UDP
    else if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        printf("UDP Packet - Source Port: %d, Dest Port: %d\n", ntohs(udp_header->source), ntohs(udp_header->dest));
    }

    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; // Network interface to capture the traffic
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    printf("Listening on %s for incoming packets...\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return 0;
}