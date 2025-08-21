//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct in_addr addr;
    u_int i;
    printf("Packet captured at %s\n", ctime((const time_t *) &header->ts.tv_sec));
    printf("Length: %d\n", header->len);
    printf("Capture length: %d\n", header->caplen);
    printf("Device: %s\n", args);

    for (i = 0; i < header->caplen; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02x ", packet[i]);
    }
    printf("\n\n");

    addr.s_addr = *((u_int *) packet + 12);
    printf("Source: %s\n", inet_ntoa(addr));

    addr.s_addr = *((u_int *) packet + 16);
    printf("Destination: %s\n", inet_ntoa(addr));

    printf("Protocol: %d\n", *((u_char *) packet + 9));
}

int main(int argc, char *argv[]) {
    char *device;
    char *filter;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    bpf_u_int32 netmask;
    int i;

    if (argc < 3) {
        printf("Usage: %s <device> <filter>\n", argv[0]);
        return 1;
    }

    device = argv[1];
    filter = argv[2];

    handle = pcap_open_live(device, 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Unable to open device: %s\n", errbuf);
        return 2;
    }

    if (pcap_compile(handle, &fp, filter, 0, netmask) == -1) {
        printf("Unable to compile filter: %s\n", pcap_geterr(handle));
        return 3;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Unable to set filter: %s\n", pcap_geterr(handle));
        return 4;
    }

    pcap_loop(handle, -1, got_packet, (u_char *) device);

    pcap_close(handle);

    return 0;
}