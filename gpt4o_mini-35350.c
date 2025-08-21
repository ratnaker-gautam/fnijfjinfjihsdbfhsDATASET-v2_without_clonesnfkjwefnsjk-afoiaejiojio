//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: energetic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header = (struct ether_header *) packet;
    struct ip *ip_header = (struct ip *) (packet + sizeof(struct ether_header));
    struct tcphdr *tcp_header = (struct tcphdr *) (packet + sizeof(struct ether_header) + sizeof(struct ip));
    
    // Print Ethernet header details
    printf("\n------ Ethernet Header ------\n");
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_dhost));
    
    // Check if the packet is IP
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        printf("\n------ IP Header ------\n");
        printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
        
        // Check if the packet is TCP
        if (ip_header->ip_p == IPPROTO_TCP) {
            printf("\n------ TCP Header ------\n");
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; 
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the specified device for packet capturing
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    printf("Starting packet capture on %s...\n", dev);

    // Capture packets in an infinite loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup: close the packet capture handle
    pcap_close(handle);
    printf("Packet capture finished. Goodbye!\n");
    return 0;
}