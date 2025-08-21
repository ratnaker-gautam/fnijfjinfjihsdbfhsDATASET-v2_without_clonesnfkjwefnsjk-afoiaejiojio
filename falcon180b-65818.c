//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0
#define MAX_PKTS 100

typedef struct {
    u_char *data;
    int len;
} packet_t;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->caplen);
    pkt->len = header->caplen;
    memcpy(pkt->data, packet, header->caplen);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[] = "tcp port 80";
    struct bpf_program fp;
    packet_t pkt;
    int count = 0;

    // Open device for capturing
    handle = pcap_open_live("eth0", SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile filter expression
    if (pcap_compile(handle, &fp, filter_str, 0, 0) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pkt.data = NULL;
    pkt.len = 0;
    count = 0;
    while (count < MAX_PKTS) {
        if (pcap_loop(handle, -1, got_packet, (u_char *) &pkt) == -1) {
            fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
        if (pkt.data!= NULL) {
            printf("Captured packet %d:\n", count++);
            printf("  Length: %d bytes\n", pkt.len);
            printf("  Data:   ");
            for (int i = 0; i < pkt.len; i++) {
                printf("%02X ", (unsigned char) pkt.data[i]);
            }
            printf("\n");
            free(pkt.data);
            pkt.data = NULL;
            pkt.len = 0;
        }
    }

    // Close device
    pcap_close(handle);

    return 0;
}