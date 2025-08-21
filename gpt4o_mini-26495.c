//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <net/ethernet.h>
#include <pcap.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *ethernet_header = (struct ethhdr *)packet;
    
    if (ntohs(ethernet_header->h_proto) == ETH_P_IP) {
        printf("Captured an IP Packet\n");

        struct iphdr *ip_header = (struct iphdr *)(packet + sizeof(struct ethhdr));

        char src_ip[INET_ADDRSTRLEN];
        char dst_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(ip_header->saddr), src_ip, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &(ip_header->daddr), dst_ip, INET_ADDRSTRLEN);
        
        printf("Source IP: %s\n", src_ip);
        printf("Destination IP: %s\n", dst_ip);
        printf("Protocol: %d\n", ip_header->protocol);

        if (ip_header->protocol == IPPROTO_TCP) {
            struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("Captured TCP Packet\n");
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
        } else if (ip_header->protocol == IPPROTO_UDP) {
            struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ethhdr) + sizeof(struct iphdr));
            printf("Captured UDP Packet\n");
            printf("Source Port: %d\n", ntohs(udp_header->source));
            printf("Destination Port: %d\n", ntohs(udp_header->dest));
        }
    } else {
        printf("Non-IP Packet, ignoring...\n");
    }
    printf("\n");
}

void start_packet_monitoring(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    printf("Attempting to open device %s for packet monitoring...\n", device);

    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    printf("Monitoring packets on device %s...\n", device);
    
    pcap_loop(handle, 0, packet_handler, NULL);
    
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network-device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *mac_accessed = "Check MAC address and IP configuration!";
    printf("%s\n", mac_accessed);

    start_packet_monitoring(argv[1]);
    
    return 0;
}