//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>
#include <time.h>

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_info(const struct ip *ip_header);
void print_tcp_info(const struct tcphdr *tcp_header);
void print_udp_info(const struct udphdr *udp_header);

// Main function
int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Discover the first network device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return 1;
    }

    printf("Using device: %s\n", dev);

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_close(handle);
    return 0;
}

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(header, packet);
}

// Print information of the captured packet
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\nPacket captured at: %s", ctime((const time_t *)&header->ts.tv_sec));

    const struct ip *ip_header = (struct ip *)(packet + 14); // 14 bytes to skip Ethernet header

    if (ip_header->ip_p == IPPROTO_TCP) {
        const struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        print_tcp_info(tcp_header);
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        const struct udphdr *udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        print_udp_info(udp_header);
    } else {
        printf("Other Protocol: %d\n", ip_header->ip_p);
    }

    print_ip_info(ip_header);
}

// Print the IP header information
void print_ip_info(const struct ip *ip_header) {
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    printf("IP Version: %d\n", ip_header->ip_v);
    printf("IP Header Length: %d bytes\n", ip_header->ip_hl * 4);
}

// Print the TCP header information
void print_tcp_info(const struct tcphdr *tcp_header) {
    printf("Protocol: TCP\n");
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("Sequence Number: %u\n", ntohl(tcp_header->seq));
    printf("Acknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));
}

// Print the UDP header information
void print_udp_info(const struct udphdr *udp_header) {
    printf("Protocol: UDP\n");
    printf("Source Port: %d\n", ntohs(udp_header->source));
    printf("Destination Port: %d\n", ntohs(udp_header->dest));
}