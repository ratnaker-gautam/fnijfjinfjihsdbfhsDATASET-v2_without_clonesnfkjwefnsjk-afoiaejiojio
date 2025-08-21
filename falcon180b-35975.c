//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    size_t len;
} packet_t;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[] = "tcp port 80";
    struct bpf_program fp;
    int optimize = 1;
    int net = 0;
    int linktype = DLT_EN10MB;
    int snaplen = SNAPLEN;
    int timeout = 1000;
    int packet_count = 0;
    packet_t packet;

    handle = pcap_open_live("eth0", snaplen, 1, timeout, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening adapter: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_loop(handle, -1, packet_handler, (u_char *) &packet) == -1) {
        fprintf(stderr, "Error looping through packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_close(handle);
    return 0;
}