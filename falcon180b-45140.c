//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: optimized
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SIZE 65535

typedef struct {
    u_char *data;
    size_t size;
} packet_t;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *packet_data = (packet_t *)args;

    if (packet_data->data == NULL) {
        packet_data->data = malloc(MAX_SIZE);
        packet_data->size = 0;
    }

    size_t new_size = packet_data->size + header->caplen;
    if (new_size > MAX_SIZE) {
        printf("Error: Packet size exceeds maximum limit.\n");
        exit(1);
    }

    memcpy(packet_data->data + packet_data->size, packet, header->caplen);
    packet_data->size += header->caplen;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_expr[100] = "tcp or udp";
    struct bpf_program fp;
    int net = 0, mask = 0xffffff00;

    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_expr, 0, net) == -1) {
        printf("Error: Invalid filter expression.\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error: Unable to set filter.\n");
        exit(1);
    }

    packet_t packet_data;
    packet_data.data = NULL;
    packet_data.size = 0;

    pcap_loop(handle, -1, packet_handler, (u_char *)&packet_data);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}