//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} packet_t;

int capture_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *)args;
    pkt->data = (u_char *)malloc(header->caplen);
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
    return 0;
}

void process_packet(packet_t *pkt) {
    u_char *data = pkt->data;
    int len = pkt->len;
    int i;
    for (i = 0; i < len; i++) {
        if (isprint(data[i])) {
            printf("%c", data[i]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    char dev[] = "eth0";
    pcap_t *handle;
    packet_t pkt;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    pkt.data = NULL;
    pkt.len = 0;

    pcap_loop(handle, -1, capture_packet, (u_char *)&pkt);

    pcap_close(handle);
    return 0;
}