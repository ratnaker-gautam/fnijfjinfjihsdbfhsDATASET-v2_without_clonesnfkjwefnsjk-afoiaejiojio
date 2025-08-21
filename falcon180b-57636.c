//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>
#include <time.h>

#define TRUE    1
#define FALSE   0
#define SNAPLEN 1514

typedef struct {
    u_int32_t src_ip;
    u_int32_t dst_ip;
    u_int16_t src_port;
    u_int16_t dst_port;
    u_int32_t seq_num;
    u_int32_t ack_num;
    u_int8_t  flags;
} TCP_HEADER;

typedef struct {
    u_int8_t  version;
    u_int8_t  ihl;
    u_int16_t tos;
    u_int32_t tot_len;
    u_int16_t id;
    u_int16_t flags;
    u_int8_t  ttl;
    u_int8_t  protocol;
    u_int16_t checksum;
    u_int32_t src_ip;
    u_int32_t dst_ip;
} IP_HEADER;

typedef struct {
    IP_HEADER ip;
    TCP_HEADER tcp;
} PACKET_DATA;

void print_packet_data(PACKET_DATA packet) {
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&packet.ip.src_ip));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&packet.ip.dst_ip));
    printf("Source Port: %d\n", ntohs(packet.tcp.src_port));
    printf("Destination Port: %d\n", ntohs(packet.tcp.dst_port));
    printf("Sequence Number: %d\n", ntohl(packet.tcp.seq_num));
    printf("Acknowledgment Number: %d\n", ntohl(packet.tcp.ack_num));
    printf("Flags: %d\n", packet.tcp.flags);
}

void packet_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PACKET_DATA data;
    memcpy(&data.ip, packet, sizeof(IP_HEADER));
    memcpy(&data.tcp, packet + sizeof(IP_HEADER), sizeof(TCP_HEADER));
    print_packet_data(data);
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    if (argc!= 2) {
        printf("Usage: %s <device>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, "tcp", 0, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, packet_callback, NULL);

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}