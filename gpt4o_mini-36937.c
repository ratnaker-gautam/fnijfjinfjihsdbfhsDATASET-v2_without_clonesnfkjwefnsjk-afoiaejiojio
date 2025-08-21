//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAX_PACKET_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct ip *ip_header, const struct tcphdr *tcp_header);
void print_udp_header(const struct ip *ip_header, const struct udphdr *udp_header);

int main(int argc, char **argv) {
    char *dev;                  // Network device
    char errbuf[PCAP_ERRBUF_SIZE];   // Error buffer
    pcap_t *handle;            // pcap handler
    struct bpf_program fp;     // Compiled filter expression
    char filter_exp[] = "ip";  // Filter expression
    bpf_u_int32 net;           // Network address
    bpf_u_int32 mask;          // Subnet mask

    // Find the first available network device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Get the network address and mask of the device
    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Error getting netmask: %s\n", errbuf);
        net = 0;
        mask = 0;
    }

    // Open the device for packet capture
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Set the filter for our capture handle
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        pcap_freecode(&fp);
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    pcap_freecode(&fp); // Free the compiled filter

    printf("Starting packet capture on device: %s\n", dev);
    
    // Start the packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle (unreachable code in this infinite loop)
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    unsigned short ip_header_len = ip_header->ip_hl * 4;

    printf("Packet captured: length %d bytes\n", header->len);
    print_ip_header(ip_header);

    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + ip_header_len);
        print_tcp_header(ip_header, tcp_header);
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header_len);
        print_udp_header(ip_header, udp_header);
    }

    printf("--------------------------------------------------\n");
}

void print_ip_header(const struct ip *ip_header) {
    char src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);
    
    printf("IP Header:\n");
    printf("\tSource IP: %s\n", src_ip);
    printf("\tDestination IP: %s\n", dst_ip);
    printf("\tProtocol: %d\n", ip_header->ip_p);
}

void print_tcp_header(const struct ip *ip_header, const struct tcphdr *tcp_header) {
    printf("TCP Header:\n");
    printf("\tSource Port: %d\n", ntohs(tcp_header->source));
    printf("\tDestination Port: %d\n", ntohs(tcp_header->dest));
    printf("\tSequence Number: %u\n", ntohl(tcp_header->seq));
    printf("\tAcknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));
    printf("\tFlags: %d\n", tcp_header->fin << 5 | tcp_header->syn << 4 | tcp_header->rst << 3 | 
           tcp_header->psh << 2 | tcp_header->ack << 1 | tcp_header->urg);
}

void print_udp_header(const struct ip *ip_header, const struct udphdr *udp_header) {
    printf("UDP Header:\n");
    printf("\tSource Port: %d\n", ntohs(udp_header->source));
    printf("\tDestination Port: %d\n", ntohs(udp_header->dest));
    printf("\tLength: %d\n", ntohs(udp_header->len));
}