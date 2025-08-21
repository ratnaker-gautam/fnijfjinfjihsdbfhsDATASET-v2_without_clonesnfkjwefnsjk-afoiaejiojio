//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define SNAP_LEN 65535  // Maximum bytes to capture per packet

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    char *dev;                // Device to capture on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;          // Live packet capture handle

    // Surprise! Let's check for the network devices in the system
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return 1;
    }
    printf("Using device: %s\n", dev);

    // Surprise again! Open the device for capturing packets
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        return 1;
    }
    
    printf("Capturing packets on device %s... Press Ctrl + C to stop.\n", dev);

    // Surprise unexpected packet capture function here
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle); // Close the packet capture
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\n--- New Packet Captured! ---\n");
    
    // We can extract Ethernet header if needed. But let's go straight to IP layer for the surprise!
    struct ip *ip_header = (struct ip *)(packet + 14); // 14 bytes for Ethernet header

    printf("Packet Length: %d\n", header->len);
    printf("IP Source: %s\n", inet_ntoa(ip_header->ip_src));
    printf("IP Destination: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("IP Protocol: %d\n", ip_header->ip_p);
    
    // Check if the packet has a TCP header
    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + sizeof(struct ip));

        printf("TCP Source Port: %d\n", ntohs(tcp_header->source));
        printf("TCP Destination Port: %d\n", ntohs(tcp_header->dest));
        
        if (tcp_header->syn) {
            printf("TCP SYN flag is set. Initiating connection...\n");
        }
        if (tcp_header->ack) {
            printf("TCP ACK flag is set. Acknowledging connection...\n");
        }
        if (tcp_header->fin) {
            printf("TCP FIN flag is set. Closing connection...\n");
        }
    }

    // Surprise! Show total captured packets count
    static int packet_count = 0;
    packet_count++;
    printf("Total Packets Captured: %d\n", packet_count);
}