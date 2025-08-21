//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: surrealist
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_FRAME_SIZE 65535
#define SNAPLEN 1514
#define DATA_LINK_TYPE 12

typedef struct {
    u_char *data;
    size_t size;
} frame_t;

void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    frame_t frame;
    frame.data = (u_char *) malloc(header->caplen);
    frame.size = header->caplen;
    memcpy(frame.data, packet, header->caplen);

    printf("Received packet: ");
    for (int i = 0; i < header->caplen; i++) {
        printf("%02X ", frame.data[i]);
    }
    printf("\n");

    free(frame.data);
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Processing packet...\n");
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    handle = pcap_create(dev, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error creating pcap handle: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, "tcp", 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, print_packet, NULL);

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}