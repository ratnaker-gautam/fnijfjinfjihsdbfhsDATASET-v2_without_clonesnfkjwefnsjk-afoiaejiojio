//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <string.h>

#define SIZE_ETHERNET 14
#define MAXPACKET 65535

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eptr;
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    const char *payload;
    int size_ip;
    int size_tcp;
    
    eptr = (struct ether_header *) packet;
    printf("Captured a Packet:\n");
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)eptr->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *)eptr->ether_dhost));

    // Increment the pointer to Arduino header
    packet += SIZE_ETHERNET;
    
    ip_header = (struct ip *) (packet + SIZE_ETHERNET);
    size_ip = ip_header->ip_hl * 4;

    if (size_ip < 20) {
        printf("Invalid IP header size: %u bytes\n", size_ip);
        return;
    }

    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *) (packet + SIZE_ETHERNET + size_ip);
            size_tcp = tcp_header->th_off * 4;

            if (size_tcp < 20) {
                printf("Invalid TCP header size: %u bytes\n", size_tcp);
                return;
            }

            payload = (u_char *)(packet + SIZE_ETHERNET + size_ip + size_tcp);
            printf("Protocol: TCP\n");
            printf("Source Port: %d\n", ntohs(tcp_header->th_sport));
            printf("Destination Port: %d\n", ntohs(tcp_header->th_dport));
            break;
        
        case IPPROTO_UDP:
            udp_header = (struct udphdr *) (packet + SIZE_ETHERNET + size_ip);
            printf("Protocol: UDP\n");
            printf("Source Port: %d\n", ntohs(udp_header->uh_sport));
            printf("Destination Port: %d\n", ntohs(udp_header->uh_dport));
            break;

        default:
            printf("Protocol: Other\n");
            break;
    }
    printf("Packet Length: %d bytes\n\n", header->len);
}

void packet_monitor(const char *dev) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the capture device
    handle = pcap_open_live(dev, MAXPACKET, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return;
    }

    // Start capturing packets
    pcap_loop(handle, 0, process_packet, NULL);
    
    // Close the capture device
    pcap_close(handle);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    packet_monitor(argv[1]);

    return 0;
}