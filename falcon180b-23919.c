//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <errno.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535

typedef struct {
    u_char *data;
    int size;
} Packet;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet*) args;
    pkt->data = malloc(header->len);
    pkt->size = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev = "eth0";
    pcap_t *handle;
    char filter_exp[] = "tcp and port 80";
    bpf_u_int32 mask;
    bpf_u_int32 net;

    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &mask, filter_exp, 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &mask)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1) {
        Packet pkt;
        pkt.data = NULL;
        pkt.size = 0;

        if (pcap_loop(handle, 0, packet_handler, (u_char*) &pkt) == -1) {
            fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }

        if (pkt.data!= NULL) {
            printf("Captured packet of size %d:\n", pkt.size);
            for (int i = 0; i < pkt.size; i++) {
                printf("%02X ", pkt.data[i]);
            }
            printf("\n");
        }

        free(pkt.data);
    }

    pcap_close(handle);
    return 0;
}