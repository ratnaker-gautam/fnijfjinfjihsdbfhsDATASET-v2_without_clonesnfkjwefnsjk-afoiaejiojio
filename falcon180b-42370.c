//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAX_PACKET_SIZE 65535

void print_packet(u_char* packet, int size) {
    struct ip* ip = (struct ip*)packet;
    struct tcphdr* tcp = (struct tcphdr*)(packet + sizeof(struct ip));
    struct udphdr* udp = (struct udphdr*)(packet + sizeof(struct ip));

    printf("IP Packet Size: %d\n", size);
    printf("Source IP: %s\n", inet_ntoa(ip->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip->ip_dst));

    if (ip->ip_p == IPPROTO_TCP) {
        printf("TCP Packet\n");
        printf("Source Port: %d\n", ntohs(tcp->source));
        printf("Destination Port: %d\n", ntohs(tcp->dest));
    } else if (ip->ip_p == IPPROTO_UDP) {
        printf("UDP Packet\n");
        printf("Source Port: %d\n", ntohs(udp->source));
        printf("Destination Port: %d\n", ntohs(udp->dest));
    }
}

void packet_handler(u_char* packet, const struct pcap_pkthdr* header, void* userdata) {
    print_packet(packet, header->len);
}

int main() {
    char* device = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle = pcap_open_live(device, BUFSIZ, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_close(handle);
    return 0;
}