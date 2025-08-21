//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 1024
#define SNAPLEN 1024
#define TRUE 1
#define FALSE 0

typedef struct packet_data {
    char *data;
    int size;
} PacketData;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketData *packet_data = (PacketData *) args;
    packet_data->data = (char *) malloc(header->caplen);
    packet_data->size = header->caplen;
    memcpy(packet_data->data, packet, header->caplen);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    PacketData packet_data;
    bpf_u_int32 net, mask;
    char filter_exp[] = "tcp or udp";

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &net, filter_exp, 0, mask)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &net)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    packet_data.data = NULL;
    packet_data.size = 0;

    while (TRUE) {
        int ret = pcap_loop(handle, 0, process_packet, &packet_data);
        if (ret == -1) {
            fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
        if (ret == 0) {
            fprintf(stdout, "Packet captured:\n");
            fprintf(stdout, "Data: %s\n", packet_data.data);
            fprintf(stdout, "Size: %d\n", packet_data.size);
        }
    }

    pcap_freecode(&net);
    pcap_close(handle);
    return 0;
}