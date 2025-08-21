//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: visionary
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SNAPLEN 1024
#define MAX_PKTS 1000

typedef struct {
    u_char *data;
    int len;
} pkt_t;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    pkt_t *pkt = (pkt_t *)args;
    pkt->data = (u_char *)malloc(header->caplen);
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pkt_t *pkts;
    int count = 0;
    int max_pkts = MAX_PKTS;

    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    pkts = (pkt_t *)malloc(max_pkts * sizeof(pkt_t));

    pcap_loop(handle, -1, got_packet, (u_char *)pkts);

    for (int i = 0; i < count; i++) {
        printf("Packet %d:\n", i);
        printf("Length: %d\n", pkts[i].len);
        printf("Data:\n");
        for (int j = 0; j < pkts[i].len; j++) {
            printf("%02X ", pkts[i].data[j]);
        }
        printf("\n");
    }

    pcap_close(handle);
    free(pkts);
    return 0;
}