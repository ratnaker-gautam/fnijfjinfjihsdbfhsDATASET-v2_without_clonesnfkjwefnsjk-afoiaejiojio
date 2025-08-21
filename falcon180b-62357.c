//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_int32_t ts_sec;
    u_int32_t ts_usec;
    u_int32_t incl_len;
    u_int32_t orig_len;
} pcap_pkthdr;

typedef struct {
    u_int8_t *data;
    int len;
} pcap_pktdata;

pcap_t *pcap_handle;
char *dev;
pcap_dumper_t *pcap_dumper;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    pcap_pktdata pktdata;
    pktdata.data = (u_int8_t *) packet;
    pktdata.len = header->caplen;
    printf("Packet captured: %d bytes\n", pktdata.len);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <interface> <output.pcap>\n", argv[0]);
        return 1;
    }

    dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (pcap_handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        return 2;
    }

    pcap_dumper = pcap_dump_open(pcap_handle, argv[2]);

    if (pcap_dumper == NULL) {
        printf("Error opening output file: %s\n", pcap_geterr(pcap_handle));
        return 3;
    }

    pcap_loop(pcap_handle, -1, packet_handler, NULL);

    pcap_dump_close(pcap_dumper);
    pcap_close(pcap_handle);

    return 0;
}