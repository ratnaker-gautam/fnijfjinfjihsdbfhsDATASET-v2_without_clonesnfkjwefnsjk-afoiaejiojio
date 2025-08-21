//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define SNAPLEN 65535
#define MAX_PKTS 10000

typedef struct packet {
    u_char *data;
    int len;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->data = (u_char *)malloc(header->len);
    pkt->len = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main(int argc, char *argv[]) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    const u_char *packet;
    Packet pkt;
    int count = 0;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(argv[1], SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        exit(1);
    }

    pkt.data = NULL;
    pkt.len = 0;

    pcap_loop(handle, -1, process_packet, (u_char *)&pkt);

    while (count < MAX_PKTS) {
        packet = pkt.data;
        if (packet!= NULL) {
            printf("Packet %d:\n", count+1);
            for (int i = 0; i < pkt.len; i++) {
                printf("%02X ", packet[i]);
            }
            printf("\n");
            count++;
        }
        pkt.data = NULL;
        pkt.len = 0;
    }

    pcap_freecode(&pkt);
    pcap_close(handle);

    return 0;
}