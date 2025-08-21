//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

#define ERR_BUF_SIZE 256

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *iph);
void print_udp_header(const struct udphdr *udph);
void print_tcp_header(const struct tcphdr *tcph);
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    char errbuf[ERR_BUF_SIZE];
    
    pcap_if_t *all_devs;
    if (pcap_findalldevs(&all_devs, errbuf) == -1) {
        fprintf(stderr, "Error finding devices: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    pcap_loop(handle, 0, packet_handler, NULL);
    
    pcap_close(handle);
    pcap_freealldevs(all_devs);
    
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(header, packet);
}

void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *iph = (struct ip*)(packet + 14); // Ethernet header is 14 bytes
    print_ip_header(iph);
    
    if (iph->ip_p == IPPROTO_UDP) {
        struct udphdr *udph = (struct udphdr*)(packet + 14 + (iph->ip_hl * 4));
        print_udp_header(udph);
    } else if (iph->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcph = (struct tcphdr*)(packet + 14 + (iph->ip_hl * 4));
        print_tcp_header(tcph);
    }
}

void print_ip_header(const struct ip *iph) {
    printf("IP Header:\n");
    printf("\tSource IP: %s\n", inet_ntoa(iph->ip_src));
    printf("\tDest IP: %s\n", inet_ntoa(iph->ip_dst));
    printf("\tProtocol: %d\n", iph->ip_p);
}

void print_udp_header(const struct udphdr *udph) {
    printf("UDP Header:\n");
    printf("\tSource Port: %u\n", ntohs(udph->source));
    printf("\tDest Port: %u\n", ntohs(udph->dest));
}

void print_tcp_header(const struct tcphdr *tcph) {
    printf("TCP Header:\n");
    printf("\tSource Port: %u\n", ntohs(tcph->source));
    printf("\tDest Port: %u\n", ntohs(tcph->dest));
}