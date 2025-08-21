//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518
#define MAX_FILTER_LEN 256

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip(const struct ip *ip_header);
void print_tcp(const struct tcphdr *tcp_header, const u_char *packet, int size_tcp);
void print_payload(const u_char *payload, int len);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    struct bpf_program fp;
    char filter_exp[MAX_FILTER_LEN] = "tcp"; // Filtering only TCP packets
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    printf("Starting packet capture on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14);  // 14 bytes for Ethernet header
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4)); // TCP header follows the IP header
    
    printf("Got a packet:\n");
    print_ip(ip_header);
    print_tcp(tcp_header, packet, ntohs(ip_header->ip_len) - (ip_header->ip_hl * 4));
    printf("\n");
}

void print_ip(const struct ip *ip_header) {
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, sizeof(dst_ip));

    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
}

void print_tcp(const struct tcphdr *tcp_header, const u_char *packet, int size_tcp) {
    printf("TCP - Source Port: %u\n", ntohs(tcp_header->source));
    printf("TCP - Destination Port: %u\n", ntohs(tcp_header->dest));
    printf("TCP - Sequence Number: %u\n", ntohl(tcp_header->seq));
    printf("TCP - Acknowledgment Number: %u\n", ntohl(tcp_header->ack_seq));

    if (size_tcp > 0) {
        printf("TCP Payload:\n");
        print_payload(packet + 14 + (tcp_header->doff * 4), size_tcp);
    }
}

void print_payload(const u_char *payload, int len) {
    for (int i = 0; i < len; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02x ", payload[i]);
    }
    printf("\n");
}