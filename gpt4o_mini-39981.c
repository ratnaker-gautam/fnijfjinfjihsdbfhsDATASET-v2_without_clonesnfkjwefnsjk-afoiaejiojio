//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ip6.h>
#include <time.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)(packet + 14); // IP header starts after the Ethernet header
    time_t timestamp = header->ts.tv_sec;
    struct tm *timeinfo = localtime(&timestamp);

    char time_str[20];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);
    printf("Time: %s | ", time_str);
    printf("Packet Length: %d bytes | ", header->len);

    printf("Source IP: %s | ", inet_ntoa(*(struct in_addr *)&ip_header->saddr));
    printf("Destination IP: %s | ", inet_ntoa(*(struct in_addr *)&ip_header->daddr));

    if (ip_header->protocol == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ihl * 4);
        printf("Protocol: TCP | Source Port: %d | Destination Port: %d\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
    } else if (ip_header->protocol == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ihl * 4);
        printf("Protocol: UDP | Source Port: %d | Destination Port: %d\n", ntohs(udp_header->source), ntohs(udp_header->dest));
    } else {
        printf("Protocol: Other\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    printf("Starting packet capture on device: %s\n", dev);
    
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle);
    return 0;
}