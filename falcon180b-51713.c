//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: satisfied
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535

pcap_t *pcap_handle;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet of size %d\n", header->len);
}

int main(int argc, char *argv[]) {
    char *dev;
    char filter_exp[100];
    pcap_t *pcap;
    char *pcap_filter = "tcp port 80";
    int opt = 1;
    int res;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <dev>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    pcap_handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    strncpy(filter_exp, pcap_filter, sizeof(filter_exp));
    res = pcap_compile(pcap_handle, &pcap, filter_exp, 1, 0);
    if (res == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    res = pcap_setfilter(pcap_handle, pcap);
    if (res == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    while (1) {
        res = pcap_dispatch(pcap_handle, 1, process_packet, NULL);
        if (res == -2) {
            fprintf(stderr, "Error reading from device: %s\n", pcap_geterr(pcap_handle));
            exit(1);
        }
    }

    return 0;
}