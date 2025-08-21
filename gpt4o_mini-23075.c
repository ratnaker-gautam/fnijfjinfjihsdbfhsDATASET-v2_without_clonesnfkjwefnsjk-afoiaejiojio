//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <net/ethernet.h>
#include <string.h>

#define MAX_PACKET_SIZE 65536

void process_packet(u_char *, const struct pcap_pkthdr *, const u_char *);
void print_ip(const struct iphdr *);

int main(int argc, char *argv[]) {
    char *dev = NULL;      
    char error_buffer[PCAP_ERRBUF_SIZE]; 
    pcap_t *handle;      

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, error_buffer);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, process_packet, NULL);

    pcap_close(handle);
    return EXIT_SUCCESS;
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *eth = (struct ethhdr *)packet;
    struct iphdr *ip = (struct iphdr *)(packet + sizeof(struct ethhdr));

    if (ntohs(eth->h_proto) == ETH_P_IP) {
        printf("Packet captured: \n");
        printf("Packet Length: %d bytes\n", header->len);
        print_ip(ip);
    }
}

void print_ip(const struct iphdr *ip) {
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &ip->saddr, source_ip, sizeof(source_ip));
    inet_ntop(AF_INET, &ip->daddr, dest_ip, sizeof(dest_ip));

    printf("Source IP: %s\n", source_ip);
    printf("Destination IP: %s\n", dest_ip);

    switch (ip->protocol) {
        case IPPROTO_TCP:
            printf("Protocol: TCP\n");
            break;
        case IPPROTO_UDP:
            printf("Protocol: UDP\n");
            break;
        case IPPROTO_ICMP:
            printf("Protocol: ICMP\n");
            break;
        default:
            printf("Protocol: Unknown (%d)\n", ip->protocol);
            break;
    }
    printf("\n");
}