//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: minimalist
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535

void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received:\n");
    printf("Packet size: %d\n", header->len);
    printf("Packet data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    struct bpf_program filter;
    char filter_str[] = "tcp port 80";
    int optimize = 1;
    int netmask = 0xffffff00;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, filter_str, optimize, netmask)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}