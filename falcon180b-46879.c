//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 1024
#define ETHERNET_HEADER_SIZE 14

typedef struct {
    unsigned char mac_dst[6];
    unsigned char mac_src[6];
    unsigned short type;
} ethernet_header_t;

typedef struct {
    unsigned short sport;
    unsigned short dport;
    unsigned short seq;
    unsigned short ack;
    unsigned char flags;
    unsigned short window;
    unsigned short checksum;
    unsigned short urg_ptr;
} tcp_header_t;

typedef struct {
    unsigned char type;
    unsigned char code;
    unsigned short checksum;
    unsigned short id;
} icmp_header_t;

void process_packet(u_char* args, const struct pcap_pkthdr* header, const u_char* packet) {
    ethernet_header_t* ethernet_header = (ethernet_header_t*) packet;
    if (ethernet_header->type == 0x0800) {
        tcp_header_t* tcp_header = (tcp_header_t*)(packet + ETHERNET_HEADER_SIZE);
        printf("TCP Packet: Source Port = %d, Destination Port = %d\n", ntohs(tcp_header->sport), ntohs(tcp_header->dport));
    } else if (ethernet_header->type == 0x0806) {
        icmp_header_t* icmp_header = (icmp_header_t*)(packet + ETHERNET_HEADER_SIZE);
        printf("ICMP Packet: Type = %d, Code = %d\n", icmp_header->type, icmp_header->code);
    }
}

int main() {
    char* dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle;
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }
    pcap_loop(handle, -1, process_packet, NULL);
    return 0;
}