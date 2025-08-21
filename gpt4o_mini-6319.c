//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <string.h>

#define MAX_PACKETS 1000

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void start_capture(char *dev, char *filter_exp);
void print_ip_header(const struct ip *ip_header);
void print_tcp_header(const struct tcphdr *tcp_header);

int main(int argc, char *argv[]) {
    char *dev;  // Device to capture packets
    char *filter_exp = "tcp";  // Default filter expression
    char errbuf[PCAP_ERRBUF_SIZE];

    // Get default device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return 1;
    }

    // Command line option to change the filter expression
    if (argc > 1) {
        filter_exp = argv[1];
    }

    // Start packet capturing
    start_capture(dev, filter_exp);

    return 0;
}

void start_capture(char *dev, char *filter_exp) {
    pcap_t *handle;  // Packet capture descriptor
    struct bpf_program fp; // Compiled filter expression
    char errbuf[PCAP_ERRBUF_SIZE];
    const int snaplen = 65535;
    const int promisc = 1;
    const int timeout = 1000;

    // Open the device for capturing
    handle = pcap_open_live(dev, snaplen, promisc, timeout, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        exit(1);
    }

    // Compile and set the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(1);
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    printf("Capturing packets on %s. Press Ctrl+C to stop.\n", dev);
    pcap_loop(handle, MAX_PACKETS, packet_handler, NULL);

    // Clean up
    pcap_freecode(&fp);
    pcap_close(handle);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;  // Pointer to the IP header
    struct tcphdr *tcp_header; // Pointer to the TCP header

    // Retrieve the IP header
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    print_ip_header(ip_header);

    // Retrieve the TCP header (assuming TCP here)
    tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4); // move to TCP header
    print_tcp_header(tcp_header);
}

void print_ip_header(const struct ip *ip_header) {
    char src[INET_ADDRSTRLEN], dst[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst, INET_ADDRSTRLEN);

    printf("IP Header: from %s to %s\n", src, dst);
}

void print_tcp_header(const struct tcphdr *tcp_header) {
    printf("TCP Header: src port %u, dst port %u\n",
           ntohs(tcp_header->source),
           ntohs(tcp_header->dest));
}