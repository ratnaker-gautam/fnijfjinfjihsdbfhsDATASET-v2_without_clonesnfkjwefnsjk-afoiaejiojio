//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

// Callback function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct udphdr *udp_header;
    struct tcphdr *tcp_header;

    // Extract the IP header from the packet
    ip_header = (struct ip*)(packet + 14); // Skip Ethernet header (14 bytes)

    // Packet details
    printf("Captured a packet:\n");
    printf("Packet length: %d bytes\n", header->len);
    printf("Protocol: %d\n", ip_header->ip_p);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    // Process UDP packets
    if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr*)(packet + 14 + (ip_header->ip_hl * 4)); // Skip IP header
        printf("This is a UDP packet:\n");
        printf("Source Port: %d\n", ntohs(udp_header->source));
        printf("Destination Port: %d\n", ntohs(udp_header->dest));
    }

    // Process TCP packets
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr*)(packet + 14 + (ip_header->ip_hl * 4)); // Skip IP header
        printf("This is a TCP packet:\n");
        printf("Source Port: %d\n", ntohs(tcp_header->source));
        printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev;             // Device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;       // Session handle

    // Check for device argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    dev = argv[1];

    // Open the capture device
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Set a filter to capture only TCP and UDP packets
    struct bpf_program fp;
    char filter_exp[] = "ip and (udp or tcp)";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Start capturing packets
    printf("Starting packet capture on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}