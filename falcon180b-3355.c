//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define MAX_DATA_SIZE 1024
#define MAX_PACKETS 1000
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

struct packet_data {
    u_char *packet;
    int size;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *data = (struct packet_data *)args;
    data->packet = (u_char *)malloc(header->caplen + header->len);
    memcpy(data->packet, packet, header->caplen + header->len);
    data->size = header->caplen + header->len;
}

void print_packet(u_char *packet, int size) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    char *payload;

    ip_header = (struct ip *)packet;
    tcp_header = (struct tcphdr *)(packet + sizeof(struct ip));
    payload = (char *)(packet + sizeof(struct ip) + sizeof(struct tcphdr));

    printf("Source IP: %s\n", inet_ntoa(*((struct in_addr *)&ip_header->ip_src)));
    printf("Destination IP: %s\n", inet_ntoa(*((struct in_addr *)&ip_header->ip_dst)));
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("Payload: %s\n\n", payload);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_expression[100] = "tcp";
    struct bpf_program fp;
    int optimize = 0;
    int netmask = 0xFFFFFFFF;
    int timeout = 1000;
    int packets = 0;
    int max_packets = MAX_PACKETS;
    struct packet_data data;

    handle = pcap_open_live("eth0", SNAPLEN, 1, timeout, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    pcap_compile(handle, &fp, filter_expression, optimize, netmask);
    pcap_setfilter(handle, &fp);

    data.packet = NULL;
    data.size = 0;

    pcap_loop(handle, -1, process_packet, (u_char *)&data);

    for (int i = 0; i < packets; i++) {
        print_packet(data.packet, data.size);
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}