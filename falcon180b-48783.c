//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <arpa/inet.h>

#define MAX_DATA_LEN 65535
#define MAX_PKTS 1000

typedef struct {
    u_char *data;
    int len;
} pkt_data;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    pkt_data data;
    data.data = (u_char*)malloc(header->caplen);
    data.len = header->caplen;
    memcpy(data.data, packet, data.len);

    // do something with the packet data
    printf("Received packet with length %d\n", data.len);
    free(data.data);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[100];
    struct bpf_program fp;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    // open the capture device
    handle = pcap_open_live(argv[1], 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    // compile the filter expression
    strcpy(filter_exp, "tcp or udp");
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // start the capture loop
    pcap_loop(handle, -1, process_packet, NULL);

    return 0;
}