//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Donald Knuth
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 65535

struct packet_data {
    u_char *data;
    int size;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *packet_data = (struct packet_data *) args;
    packet_data->data = (u_char *) malloc(header->len);
    if (packet_data->data == NULL) {
        fprintf(stderr, "Error: failed to allocate memory for packet data.\n");
        exit(1);
    }
    packet_data->size = header->len;
    memcpy(packet_data->data, packet, header->len);
}

int main(int argc, char **argv) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter_program;
    char filter_expr[100] = "tcp or udp";
    int optimize = 1;
    int netmask = 0xffffff00;
    int snapshot_len = MAX_SIZE;
    struct packet_data packet_data;

    if (argc >= 2) {
        dev = argv[1];
    }

    handle = pcap_open_live(dev, snapshot_len, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter_program, filter_expr, optimize, netmask)!= 0) {
        fprintf(stderr, "Error: failed to compile filter expression.\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &filter_program)!= 0) {
        fprintf(stderr, "Error: failed to set filter.\n");
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, (u_char *) &packet_data);

    pcap_freecode(&filter_program);
    pcap_close(handle);

    return 0;
}