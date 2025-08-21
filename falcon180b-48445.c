//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

pcap_t *pcap_handle;
char *dev;
pcap_dumper_t *pcap_dumper;

void packet_handler(u_char *arg, const struct pcap_pkthdr *header, const u_char *packet) {
    FILE *fp;
    fp = fopen("captured_packets.pcap", "ab");
    if (fp == NULL) {
        printf("Error: Could not open file 'captured_packets.pcap'.\n");
        exit(1);
    }
    fwrite(header, sizeof(struct pcap_pkthdr), 1, fp);
    fwrite(packet, header->caplen, 1, fp);
    fclose(fp);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    int ret;

    dev = "eth0";
    pcap_handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (pcap_handle == NULL) {
        printf("Error: Could not open device '%s': %s\n", dev, errbuf);
        exit(1);
    }

    pcap_dumper = pcap_dump_open(pcap_handle, "captured_packets.pcap");

    if (pcap_dumper == NULL) {
        printf("Error: Could not open file 'captured_packets.pcap'.\n");
        exit(1);
    }

    pcap_loop(pcap_handle, -1, packet_handler, NULL);

    pcap_dump_close(pcap_dumper);
    pcap_close(pcap_handle);

    return 0;
}