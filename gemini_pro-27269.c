//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: accurate
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

void process_packet(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes) {
    struct ether_header *eth;
    struct ip *ip;
    struct tcphdr *tcp;
    struct udphdr *udp;
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    eth = (struct ether_header *) bytes;
    ip = (struct ip *) (bytes + sizeof(struct ether_header));
    switch (ip->ip_p) {
        case IPPROTO_TCP:
            tcp = (struct tcphdr *) (bytes + sizeof(struct ether_header) + sizeof(struct ip));
            inet_ntop(AF_INET, &ip->ip_src.s_addr, src_ip, INET_ADDRSTRLEN);
            inet_ntop(AF_INET, &ip->ip_dst.s_addr, dst_ip, INET_ADDRSTRLEN);
            printf("TCP Packet: %s:%d -> %s:%d\n", src_ip, ntohs(tcp->th_sport), dst_ip, ntohs(tcp->th_dport));
            break;
        case IPPROTO_UDP:
            udp = (struct udphdr *) (bytes + sizeof(struct ether_header) + sizeof(struct ip));
            inet_ntop(AF_INET, &ip->ip_src.s_addr, src_ip, INET_ADDRSTRLEN);
            inet_ntop(AF_INET, &ip->ip_dst.s_addr, dst_ip, INET_ADDRSTRLEN);
            printf("UDP Packet: %s:%d -> %s:%d\n", src_ip, ntohs(udp->uh_sport), dst_ip, ntohs(udp->uh_dport));
            break;
        default:
            break;
    }
}

int main() {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    char filter_exp[] = "tcp and port 80";

    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a suitable device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return EXIT_SUCCESS;
}