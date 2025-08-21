//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const u_char *packet);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_if_t *alldevs;
    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        fprintf(stderr, "Error in pcap_findalldevs: %s\n", errbuf);
        return 1;
    }

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);
    
    pcap_close(handle);
    pcap_freealldevs(alldevs);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    print_ip_header(ip_header);
}

void print_ip_header(const u_char *packet) {
    struct ip *ip = (struct ip *)packet;
    char src[INET_ADDRSTRLEN];
    char dst[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(ip->ip_src), src, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip->ip_dst), dst, INET_ADDRSTRLEN);
    
    printf("Source IP: %s\n", src);
    printf("Destination IP: %s\n", dst);
    printf("Protocol: %d\n", ip->ip_p);
    printf("Header Length: %d\n", ip->ip_hl * 4);
    printf("\n");
}