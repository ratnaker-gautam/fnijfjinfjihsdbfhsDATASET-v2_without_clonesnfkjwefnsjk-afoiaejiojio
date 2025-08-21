//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    int len = header->len;
    char *data = (char *)packet;

    printf("Packet captured:\n");
    printf("Length: %d\n", len);
    printf("Data: ");

    for (int i = 0; i < len; i++) {
        printf("%02X ", data[i]);
    }

    printf("\n");
}

int main() {
    char *dev = "eth0";
    char filter_exp[] = "tcp or udp";
    struct bpf_program fp;
    int optimize = 1, netmask = 32;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 1, netmask)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}