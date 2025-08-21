//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAP_LEN 65535
#define MAX_PACKETS 100

struct packet_info {
    u_char *data;
    int len;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *info = (struct packet_info *) args;
    memcpy(info->data, packet, header->len);
    info->len = header->len;
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;
    char filter_exp[] = "tcp port 80";
    int net = 0, mask = 0xffffff;
    struct packet_info packet_info;

    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, filter_exp, 0, net)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    packet_info.data = malloc(SNAP_LEN);
    packet_info.len = 0;

    pcap_loop(handle, -1, process_packet, (u_char *) &packet_info);

    free(packet_info.data);
    pcap_close(handle);

    return 0;
}