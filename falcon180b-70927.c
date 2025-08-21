//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0

char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char* args, const struct pcap_pkthdr* pkthdr, const u_char* packet) {
    printf("Received packet with length %d\n", pkthdr->caplen);
}

int main(int argc, char** argv) {
    pcap_t* handle;
    char* dev;
    char filter_str[100] = "tcp";
    struct bpf_program fp;
    int ret = 0;
    int i = 0;

    // Check if correct number of arguments are provided
    if (argc!= 3) {
        printf("Usage:./program <interface> <filter>\n");
        return 1;
    }

    // Open the network interface
    dev = argv[1];
    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        return -1;
    }

    // Compile and set the filter
    ret = pcap_compile(handle, &fp, filter_str, 0, 0);

    if (ret == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        return -2;
    }

    ret = pcap_setfilter(handle, &fp);

    if (ret == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        return -3;
    }

    // Start capturing packets
    pcap_loop(handle, -1, process_packet, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}