//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: standalone
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKET_SIZE 1024
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet of length %d:\n", header->len);
    printf("---------------------------------------------\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Callback function to capture packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open device for capturing
    handle = pcap_open_live(dev, SNAPLEN, 0, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live() failed: %s\n", errbuf);
        exit(1);
    }

    // Set filter to capture all packets
    memset(&filter, 0, sizeof(filter));
    if (pcap_compile(handle, &filter, "tcp or udp", 0, 0)!= 0) {
        fprintf(stderr, "pcap_compile() failed\n");
        exit(1);
    }

    // Set callback function for capturing packets
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "pcap_setfilter() failed\n");
        exit(1);
    }

    // Start capturing packets
    if (pcap_loop(handle, -1, packet_handler, NULL)!= 0) {
        fprintf(stderr, "pcap_loop() failed\n");
        exit(1);
    }

    return 0;
}