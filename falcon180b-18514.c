//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: artistic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

pcap_t *pcap_handle;
char *dev;
char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *args, const struct pcap_pkthdr *header,
        const u_char *packet) {
    struct iphdr *ip_header;
    struct tcphdr *tcp_header;
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    char src_port[6];
    char dst_port[6];

    ip_header = (struct iphdr *) packet;
    tcp_header = (struct tcphdr *) (packet + sizeof(struct iphdr));

    inet_ntop(AF_INET, &ip_header->saddr, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_header->daddr, dst_ip, INET_ADDRSTRLEN);

    snprintf(src_port, 6, "%d", ntohs(tcp_header->source));
    snprintf(dst_port, 6, "%d", ntohs(tcp_header->dest));

    printf("Packet from %s:%s to %s:%s\n", src_ip, src_port, dst_ip, dst_port);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    pcap_handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(pcap_handle, -1, packet_handler, NULL);

    pcap_close(pcap_handle);
    return 0;
}