//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <signal.h>
#include <unistd.h>

#define MAXBYTES2CAPTURE 2048
#define PROTOCOLS 3
#define TCP_FLAG_MASK 0x3F

void packet_handler(u_char *, const struct pcap_pkthdr *, const u_char *);
void signal_handler(int signum);
void check_packet(const struct ip *, const u_char *);
void print_ip_header(const struct ip *);
void print_tcp_header(const struct tcphdr *);
void print_udp_header(const struct udphdr *);
void print_packet_info(const u_char *, int);
void analyze_packet(const u_char *, int);

volatile sig_atomic_t stop = 0;

void signal_handler(int signum) {
    stop = 1;
}

int main(int argc, char *argv[]) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    dev = argv[1];

    signal(SIGINT, signal_handler);

    handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    printf("Listening on %s...\n", dev);
    
    while (!stop) {
        pcap_loop(handle, 10, packet_handler, NULL);
    }

    pcap_close(handle);
    printf("Finished monitoring. Exiting safely.\n");
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header

    check_packet(ip_header, packet);
}

void check_packet(const struct ip *ip_header, const u_char *packet) {
    struct protoent *protoent;
    char protocol[16];
    int ip_header_length = ip_header->ip_hl * 4;

    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            protoent = getprotobyname("TCP");
            snprintf(protocol, sizeof(protocol), "TCP");
            analyze_packet(packet, ip_header_length);
            break;
        case IPPROTO_UDP:
            protoent = getprotobyname("UDP");
            snprintf(protocol, sizeof(protocol), "UDP");
            analyze_packet(packet, ip_header_length);
            break;
        case IPPROTO_ICMP:
            protoent = getprotobyname("ICMP");
            snprintf(protocol, sizeof(protocol), "ICMP");
            analyze_packet(packet, ip_header_length);
            break;
        default:
            snprintf(protocol, sizeof(protocol), "OTHER");
            break;
    }

    printf("Captured a %s packet from %s\n", protocol, inet_ntoa(ip_header->ip_src));
}

void analyze_packet(const u_char *packet, int length) {
    printf("Analyzing packet of length: %d...\n", length);
    // Additional analysis could go here, for paranoia's sake
}

void print_ip_header(const struct ip *ip) {
    printf("IP Header:\n");
    printf("   From: %s\n", inet_ntoa(ip->ip_src));
    printf("     To: %s\n", inet_ntoa(ip->ip_dst));
    printf(" Protocol: %d\n", ip->ip_p);
}

void print_tcp_header(const struct tcphdr *tcp) {
    printf("TCP Header:\n");
    printf("   Source Port: %d\n", ntohs(tcp->source));
    printf("   Destination Port: %d\n", ntohs(tcp->dest));
    printf("   Flags: %x\n", (ntohs(tcp->th_flags) & TCP_FLAG_MASK));
}

void print_udp_header(const struct udphdr *udp) {
    printf("UDP Header:\n");
    printf("   Source Port: %d\n", ntohs(udp->source));
    printf("   Destination Port: %d\n", ntohs(udp->dest));
}