//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 65536

typedef struct {
    u_char *data;
    u_int len;
} pkt_t;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    pkt_t *pkt = (pkt_t *)args;
    pkt->data = malloc(header->caplen);
    if (pkt->data == NULL) {
        printf("Error: failed to allocate memory for packet data.\n");
        exit(1);
    }
    memcpy(pkt->data, packet, header->caplen);
    pkt->len = header->caplen;
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    char filter_exp[] = "tcp port 80";
    bpf_u_int32 mask;
    bpf_u_int32 net;
    pkt_t pkt;

    /* Open device for capturing */
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    /* Compile and set filter */
    if (pcap_compile(handle, &mask, filter_exp, 0, net)!= 0) {
        printf("Error: failed to compile filter expression.\n");
        exit(1);
    }
    if (pcap_setfilter(handle, &mask)!= 0) {
        printf("Error: failed to set filter.\n");
        exit(1);
    }

    /* Allocate memory for packet data */
    pkt.data = NULL;
    pkt.len = 0;

    /* Start capturing packets */
    if (pcap_loop(handle, -1, got_packet, (u_char *)&pkt) == -1) {
        printf("Error: failed to capture packets.\n");
        exit(1);
    }

    /* Close device and exit */
    pcap_close(handle);
    return 0;
}