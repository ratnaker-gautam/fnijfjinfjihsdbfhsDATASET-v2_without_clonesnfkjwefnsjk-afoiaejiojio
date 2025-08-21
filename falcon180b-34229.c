//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: inquisitive
/* This is a unique C Packet Capturer with pcap library example program. It demonstrates how to capture packets using the pcap library and display them in a human-readable format. */

#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define PROMISCUOUS 1

char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured:\n");
    printf("Size: %d\n", header->len);
    printf("Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main() {
    pcap_t *handle;
    char *dev = "eth0";
    char filter_exp[] = "tcp";
    struct bpf_program fp;
    int ret;

    handle = pcap_open_live(dev, SNAPLEN, PROMISCUOUS, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening capture device: %s\n", errbuf);
        exit(1);
    }

    ret = pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN);
    if (ret == -1) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    ret = pcap_setfilter(handle, &fp);
    if (ret == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}