//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define SNAPLEN 65535
#define BUFSIZ 1024*1024

char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    fprintf(stdout, "Received packet of length %d\n", header->len);
}

int main() {
    char *dev;
    pcap_t *handle;
    char filter_str[100];
    struct bpf_program filter;

    dev = "eth0"; // Change this to the desired interface

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    sprintf(filter_str, "tcp port 80"); // Change this to the desired filter

    if (pcap_compile(handle, &filter, filter_str, 1, 0) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1) {
        char buf[BUFSIZ];
        int res = pcap_loop(handle, -1, process_packet, NULL);
        if (res == -1) {
            fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
            exit(1);
        }
        if (res == 0) {
            fprintf(stdout, "No packets received\n");
        }
    }

    pcap_close(handle);
    return 0;
}