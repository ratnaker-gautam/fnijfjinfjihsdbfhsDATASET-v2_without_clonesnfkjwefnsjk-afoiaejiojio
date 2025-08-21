//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Dennis Ritchie
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
char filter_str[100] = "tcp port 80";
struct bpf_program filter;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet with size: %d\n", header->len);
    printf("Packet data:\n");
    for(int i=0; i<header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    if(argc > 1) {
        dev = argv[1];
    }

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if(handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    if(pcap_compile(handle, &filter, filter_str, 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    if(pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the device
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}