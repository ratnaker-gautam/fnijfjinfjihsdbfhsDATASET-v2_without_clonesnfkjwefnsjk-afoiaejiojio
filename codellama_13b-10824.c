//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: interoperable
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024
#define TIMEOUT 1000

int main(int argc, char **argv) {
    char *device, *filter;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct pcap_pkthdr *header;
    const u_char *packet;
    int ret;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <device> <filter>\n", argv[0]);
        exit(1);
    }

    device = argv[1];
    filter = argv[2];

    handle = pcap_open_live(device, BUFSIZE, 1, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(1);
    }

    ret = pcap_compile(handle, &filter, filter, 0, PCAP_NETMASK_UNKNOWN);
    if (ret == -1) {
        fprintf(stderr, "Could not compile filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    ret = pcap_setfilter(handle, &filter);
    if (ret == -1) {
        fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1) {
        ret = pcap_next_ex(handle, &header, &packet);
        if (ret == 1) {
            printf("Packet received: ");
            print_packet(handle, header, packet);
        } else if (ret == 0) {
            printf("Timeout\n");
        } else {
            printf("Error: %s\n", pcap_geterr(handle));
            break;
        }
    }

    pcap_close(handle);

    return 0;
}

void print_packet(pcap_t *handle, struct pcap_pkthdr *header, const u_char *packet) {
    int i;
    for (i = 0; i < header->caplen; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}