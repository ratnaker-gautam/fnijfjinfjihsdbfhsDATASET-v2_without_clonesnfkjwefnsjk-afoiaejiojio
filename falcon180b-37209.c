//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

typedef struct {
    u_char *data;
    size_t size;
} PacketData;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketData *packet_data = (PacketData *) args;
    packet_data->data = (u_char *) malloc(header->caplen);
    packet_data->size = header->caplen;
    memcpy(packet_data->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    bpf_u_int32 net, mask;
    char filter_str[100];
    struct bpf_program fp;
    PacketData packet_data;

    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    net = (bpf_u_int32) (htonl(0x00000000));
    mask = (bpf_u_int32) (htonl(0xffffffff));

    snprintf(filter_str, sizeof(filter_str), "ip and host 192.168.1.100");

    if (pcap_compile(handle, &fp, filter_str, 1, mask) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1) {
        pcap_loop(handle, -1, process_packet, &packet_data);
    }

    return 0;
}