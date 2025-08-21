//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PKT_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)(packet + 14); // Assuming Ethernet header is 14 bytes
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    char src_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];
    int ip_header_length = ip_header->ihl * 4;

    inet_ntop(AF_INET, &(ip_header->saddr), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->daddr), dest_ip, INET_ADDRSTRLEN);

    printf("Packet intercepted:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: ");

    switch (ip_header->protocol) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr*)(packet + 14 + ip_header_length);
            printf("TCP\n");
            printf("Source Port: %u\n", ntohs(tcp_header->source));
            printf("Destination Port: %u\n", ntohs(tcp_header->dest));
            break;
        case IPPROTO_UDP:
            udp_header = (struct udphdr*)(packet + 14 + ip_header_length);
            printf("UDP\n");
            printf("Source Port: %u\n", ntohs(udp_header->source));
            printf("Destination Port: %u\n", ntohs(udp_header->dest));
            break;
        case IPPROTO_ICMP:
            printf("ICMP\n");
            break;
        default:
            printf("Unknown Protocol\n");
            break;
    }
    printf("Packet Length: %d bytes\n", header->len);
    printf("-----------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    handle = pcap_open_live(dev, MAX_PKT_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Setting the filter for capturing only TCP and UDP
    struct bpf_program fp;
    char filter_exp[] = "tcp or udp";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    pcap_freecode(&fp);
    
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle);
    return EXIT_SUCCESS;
}