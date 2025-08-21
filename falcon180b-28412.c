//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 65536
#define SNAP_LEN 1514
#define PCAP_ERRBUF_SIZE 256

char errbuf[PCAP_ERRBUF_SIZE];
pcap_t *handle;
char *dev;
pcap_dumper_t *dumper;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received on %s:\n", dev);
    printf("Size: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        if (isprint(packet[i])) {
            printf("%c", packet[i]);
        } else {
            printf(". ");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <device> <output_file>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];
    char *output_file = argv[2];

    handle = pcap_open_live(dev, BUF_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    dumper = pcap_dump_open(handle, output_file);
    if (dumper == NULL) {
        printf("Error opening output file: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}