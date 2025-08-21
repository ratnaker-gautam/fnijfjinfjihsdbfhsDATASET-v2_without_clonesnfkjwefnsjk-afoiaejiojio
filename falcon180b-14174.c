//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define SNAPLEN 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} packet_data;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_data *data = (packet_data *)args;
    data->data = (u_char *)malloc(header->caplen);
    data->len = header->caplen;
    memcpy(data->data, packet, header->caplen);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[] = "tcp port 80";
    struct bpf_program filter;
    packet_data data;
    data.data = NULL;
    data.len = 0;

    handle = pcap_open_live("eth0", SNAPLEN, TRUE, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening capture device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, filter_str, 0, 0)!= 0) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, (u_char *)&data);

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}