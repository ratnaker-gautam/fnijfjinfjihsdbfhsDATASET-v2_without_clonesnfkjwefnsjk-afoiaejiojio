//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

#define SNAPLEN 1514
#define MAX_PACKETS 100

char errbuf[PCAP_ERRBUF_SIZE];

void got_packet(u_char* args, const struct pcap_pkthdr* pkthdr, const u_char* packet) {
    printf("Packet received with length %d\n", pkthdr->caplen);
}

int main(int argc, char *argv[]) {
    char *dev;
    char filter_exp[30] = "tcp and dst port 80";
    pcap_t *desc;
    struct bpf_program fp;
    char *net = "10.0.2.0/24";
    bpf_u_int32 mask = 0xffffff00;
    bpf_u_int32 netp = 0x1000002;
    int ret = 0;
    int i = 0;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    desc = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (desc == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(desc, &fp, filter_exp, 1, mask)!= 0) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(desc));
        exit(1);
    }

    if (pcap_setfilter(desc, &fp)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(desc));
        exit(1);
    }

    while (pcap_dispatch(desc, 1, got_packet, NULL)!= -1) {
        if (++i == MAX_PACKETS) {
            break;
        }
    }

    pcap_freecode(&fp);
    pcap_close(desc);

    return 0;
}