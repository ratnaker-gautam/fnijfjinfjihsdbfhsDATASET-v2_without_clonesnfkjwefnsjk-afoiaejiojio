//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_SNAPLEN 65535
#define MAX_PKT_COUNT 1000

typedef struct {
    u_char *data;
    size_t size;
} pkt_data_t;

void print_pkt_data(u_char *data, size_t size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void process_packet(u_char *data, size_t size, void *user) {
    pkt_data_t *pkt_data = (pkt_data_t *) user;
    if (pkt_data->size + size > MAX_SNAPLEN) {
        fprintf(stderr, "Packet truncated\n");
        return;
    }
    memcpy(pkt_data->data + pkt_data->size, data, size);
    pkt_data->size += size;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[] = "tcp or udp";
    struct bpf_program filter;
    pkt_data_t pkt_data = {0};

    handle = pcap_open_live("eth0", BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening network interface: %s\n", errbuf);
        return 1;
    }

    if (pcap_compile(handle, &filter, filter_str, 0, PCAP_NETMASK_UNKNOWN)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    printf("Capturing packets...\n");
    while (pcap_loop(handle, -1, process_packet, &pkt_data) >= 0) {
        if (pkt_data.size > 0) {
            printf("Captured packet:\n");
            print_pkt_data(pkt_data.data, pkt_data.size);
        }
        pkt_data.size = 0;
    }

    pcap_freecode(&filter);
    pcap_close(handle);
    return 0;
}