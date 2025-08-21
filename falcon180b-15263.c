//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <pcap/pcap.h>

struct packet_data {
    u_char *packet;
    int len;
};

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *data = (struct packet_data *) args;
    data->packet = packet;
    data->len = header->len;
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    char filter_exp[] = "tcp port 80";
    int net = 0, mask = 0xffffff00, ret, i;
    struct packet_data data;

    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Error looking up network for device %s: %s\n", dev, errbuf);
        exit(1);
    }

    handle = pcap_open_live(dev, 65535, 0, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening live capture for device %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, mask)!= 0) {
        fprintf(stderr, "Error compiling filter for device %s: %s\n", dev, pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter for device %s: %s\n", dev, pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, (u_char *) &data);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}