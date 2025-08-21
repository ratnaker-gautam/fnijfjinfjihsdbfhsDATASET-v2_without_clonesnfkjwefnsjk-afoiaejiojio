//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: irregular
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>

/* Function to print the packet details */
void print_packet(const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header;
    const struct udphdr *udp_header;
    const struct tcphdr *tcp_header;
    
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    printf("Packet Size: %d bytes\n", header->len);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    
    switch(ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("Protocol: TCP\n");
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
            break;

        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("Protocol: UDP\n");
            printf("Source Port: %d\n", ntohs(udp_header->source));
            printf("Destination Port: %d\n", ntohs(udp_header->dest));
            break;

        default:
            printf("Protocol: Other\n");
            break;
    }
    printf("--------------------------------------------\n");
}

/* Callback function to process captured packets */
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(header, packet);
}

/* Main function to set up the packet capture */
int main(int argc, char *argv[]) {
    char *device, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }
    
    device = argv[1]; // Device name passed as argument
    
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if(handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return 2;
    }
    
    printf("Starting to capture packets on interface %s...\n", device);
    
    pcap_loop(handle, 0, packet_handler, NULL); // Infinite loop to capture packets
    
    pcap_close(handle); // Cleanup
    return 0;
}