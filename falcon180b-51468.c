//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATA_SIZE 1024
#define MAX_PACKETS 1000

struct packet_data {
    uint8_t *data;
    size_t size;
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *data = (struct packet_data *)args;
    if (data->size + header->caplen > MAX_DATA_SIZE) {
        printf("Packet truncated\n");
        return;
    }
    memcpy(data->data + data->size, packet, header->caplen);
    data->size += header->caplen;
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    char filter_exp[100] = "tcp";
    struct bpf_program fp;
    int net = 0;
    int mask = 0xffffff00;
    struct packet_data data = {0};

    if (argc > 1) {
        dev = argv[1];
    }

    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, net)!= 0) {
        fprintf(stderr, "Error compiling filter\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter\n");
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, (u_char *)&data);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}