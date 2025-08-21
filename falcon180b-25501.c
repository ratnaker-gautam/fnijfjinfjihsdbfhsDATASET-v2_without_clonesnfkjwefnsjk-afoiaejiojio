//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: funny
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

// Function to print the captured packets
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Callback function for capturing packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[100] = "tcp and dst port 80";
    struct bpf_program fp;

    // Open the device for capturing
    handle = pcap_open_live("eth0", SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture packets
    pcap_loop(handle, -1, packet_handler, NULL);

    return 0;
}