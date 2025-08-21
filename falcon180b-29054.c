//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>

#define MAX_SNAPLEN 65535
#define MAX_PKTS 1000

char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *user, const struct pcap_pkthdr *h, const u_char *sp) {
    printf("Packet received: %d bytes\n", h->caplen);
}

int main(int argc, char *argv[]) {
    char *dev;
    char filter_exp[100] = "tcp or udp";
    struct bpf_program fp;
    pcap_t *handle;
    int i, j, ret, count = 0;
    char *pkt_data;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    // Open the device for capturing
    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live() failed: %s\n", errbuf);
        exit(1);
    }

    // Set the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "pcap_compile() failed\n");
        exit(1);
    }

    // Apply the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "pcap_setfilter() failed\n");
        exit(1);
    }

    // Start capturing packets
    while (1) {
        ret = pcap_dispatch(handle, 1, packet_handler, NULL);
        if (ret == -1) {
            fprintf(stderr, "pcap_dispatch() failed: %s\n", pcap_geterr(handle));
            exit(1);
        } else if (ret == 0) {
            fprintf(stdout, "pcap_dispatch() timed out\n");
        } else if (ret > 0) {
            count++;
        }

        if (count >= MAX_PKTS) {
            break;
        }
    }

    // Close the device
    pcap_close(handle);

    return 0;
}