//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 65535
#define MAX_PACKETS 1000
#define PORT_HTTP 80
#define PORT_FTP 21

struct packet_header {
    u_int32_t source_ip;
    u_int32_t dest_ip;
    u_int32_t source_port;
    u_int32_t dest_port;
    u_int32_t protocol;
};

struct packet {
    struct packet_header header;
    char payload[MAX_PACKET_SIZE];
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet pkt;
    struct iphdr *ip_header = (struct iphdr *) packet;
    struct tcphdr *tcp_header = (struct tcphdr *) (packet + sizeof(struct iphdr));

    if(ip_header->protocol == IPPROTO_TCP) {
        pkt.header.source_ip = ip_header->saddr;
        pkt.header.dest_ip = ip_header->daddr;
        pkt.header.source_port = ntohs(tcp_header->source);
        pkt.header.dest_port = ntohs(tcp_header->dest);
        pkt.header.protocol = IPPROTO_TCP;

        if(pkt.header.source_port == PORT_HTTP || pkt.header.dest_port == PORT_HTTP) {
            printf("HTTP packet detected\n");
        }
        else if(pkt.header.source_port == PORT_FTP || pkt.header.dest_port == PORT_FTP) {
            printf("FTP packet detected\n");
        }
    }
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[50];
    struct bpf_program fp;

    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 0, errbuf);

    if(handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    sprintf(filter_str, "tcp port %d or tcp port %d", PORT_HTTP, PORT_FTP);

    if(pcap_compile(handle, &fp, filter_str, 1, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if(pcap_setfilter(handle, &fp) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}