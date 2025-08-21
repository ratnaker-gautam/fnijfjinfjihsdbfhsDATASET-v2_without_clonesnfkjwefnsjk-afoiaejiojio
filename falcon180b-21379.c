//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 1024
#define MAX_SNAPLEN 65535
#define SNAPLEN 65535

/* callback function for packet processing */
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received with size %d\n", header->len);
}

/* callback function for error handling */
void error_callback(u_char *args, const char *errbuf) {
    fprintf(stderr, "Error: %s\n", errbuf);
    exit(1);
}

/* main function */
int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE]; // buffer for error messages
    pcap_t *handle; // packet capture handle
    char filter_exp[20] = "tcp"; // filter expression for TCP packets
    struct bpf_program filter; // compiled filter program

    /* open the network interface for capturing packets */
    handle = pcap_open_live(argv[1], MAX_SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    /* compile the filter expression */
    if (pcap_compile(handle, &filter, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* set the filter for the capture session */
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* start the capture loop */
    pcap_loop(handle, 0, process_packet, NULL);

    return 0;
}