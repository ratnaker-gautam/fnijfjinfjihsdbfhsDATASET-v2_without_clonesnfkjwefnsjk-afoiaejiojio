//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAPLEN 1514
#define BUFSIZ 1024*1024

typedef struct {
    u_int32_t ts_sec;
    u_int32_t ts_usec;
    u_int32_t caplen;
    u_int32_t len;
    u_char* data;
} packet_t;

void process_packet(u_char* arg, const struct pcap_pkthdr* pkthdr, const u_char* packet) {
    packet_t* packet_data = (packet_t*) arg;
    packet_data->ts_sec = pkthdr->ts.tv_sec;
    packet_data->ts_usec = pkthdr->ts.tv_usec;
    packet_data->caplen = pkthdr->caplen;
    packet_data->len = pkthdr->len;
    packet_data->data = (u_char*) malloc(pkthdr->caplen);
    memcpy(packet_data->data, packet, pkthdr->caplen);
}

int main(int argc, char** argv) {
    char* dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle;
    pcap_dumper_t* dumper;
    char filename[100];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        exit(1);
    }

    sprintf(filename, "%s.pcap", argv[1]);

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening live capture device: %s\n", errbuf);
        exit(2);
    }

    dumper = pcap_dump_open(handle, filename);
    if (dumper == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", pcap_geterr(handle));
        exit(3);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return 0;
}