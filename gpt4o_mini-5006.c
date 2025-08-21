//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>

#define BUFSIZE 65536 // Buffer size to capture packets

// Function to handle incoming packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // skip Ethernet header
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    char src_addr[INET_ADDRSTRLEN];
    char dst_addr[INET_ADDRSTRLEN];

    // Convert source and destination addresses to string
    inet_ntop(AF_INET, &(ip_header->ip_src), src_addr, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_addr, INET_ADDRSTRLEN);

    // Check IP protocol type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4);
            printf("TCP Packet: %s:%d -> %s:%d\n", src_addr, ntohs(tcp_header->source), dst_addr, ntohs(tcp_header->dest));
            break;
        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + 14 + ip_header->ip_hl * 4);
            printf("UDP Packet: %s:%d -> %s:%d\n", src_addr, ntohs(udp_header->source), dst_addr, ntohs(udp_header->dest));
            break;
        default:
            printf("Other Protocol(%d): %s -> %s\n", ip_header->ip_p, src_addr, dst_addr);
            break;
    }
}

void handle_error(const char *msg, const char *info) {
    fprintf(stderr, "%s: %s\n", msg, info);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the capture interface
    handle = pcap_open_live(dev, BUFSIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        handle_error("Failed to open device", errbuf);
    }

    // Set a filter for TCP and UDP packets, if needed
    struct bpf_program fp;
    char filter_exp[] = "tcp or udp";

    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        handle_error("Failed to compile filter", pcap_geterr(handle));
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        handle_error("Failed to set filter", pcap_geterr(handle));
    }

    printf("Listening on %s...\n", dev);

    // Capture packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    return EXIT_SUCCESS;
}