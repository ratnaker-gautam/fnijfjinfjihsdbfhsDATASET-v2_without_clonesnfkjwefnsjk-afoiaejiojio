//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_SNAPLEN 65535
#define TRUE 1
#define FALSE 0
#define ETHER_TYPE_IP 0x0800
#define ETHER_TYPE_ARP 0x0806

typedef struct {
    u_char *data;
    int len;
} packet_t;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *packet_data = (packet_t *) args;
    packet_data->data = (u_char *) malloc(header->len);
    packet_data->len = header->len;
    memcpy(packet_data->data, packet, header->len);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dump_handle;
    char filename[50];
    packet_t packet_data;

    handle = pcap_open_live(dev, MAX_SNAPLEN, TRUE, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    sprintf(filename, "capture.pcap");
    dump_handle = pcap_dump_open(handle, filename);
    if (dump_handle == NULL) {
        printf("Error opening output file: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, (u_char *) &packet_data);

    pcap_dump_close(dump_handle);
    pcap_close(handle);

    return 0;
}