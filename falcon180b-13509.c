//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: genious
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 65535

struct packet {
    u_char *data;
    int len;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet *pkt = (struct packet *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    if (pkt->data == NULL) {
        fprintf(stderr, "Error allocating memory for packet data.\n");
        exit(1);
    }
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct packet pkt;
    int ret;

    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    pkt.data = NULL;
    pkt.len = 0;

    ret = pcap_loop(handle, -1, process_packet, (u_char *) &pkt);

    if (ret == -1) {
        fprintf(stderr, "Error in pcap_loop: %s\n", pcap_geterr(handle));
        exit(1);
    } else if (ret == 0) {
        fprintf(stderr, "No packets received.\n");
        exit(1);
    }

    pcap_close(handle);
    free(pkt.data);
    return 0;
}