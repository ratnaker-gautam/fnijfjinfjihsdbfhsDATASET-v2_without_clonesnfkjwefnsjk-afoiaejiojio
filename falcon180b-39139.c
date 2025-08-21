//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0

// Function to print packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Size: %d\n", header->len);
    printf("Packet Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle captured packets
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

// Function to capture packets
int capture_packets(pcap_t *handle, int count) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *pcap = pcap_open_live("eth0", BUF_SIZE, TRUE, 0, errbuf);

    if (pcap == NULL) {
        fprintf(stderr, "Error capturing packets: %s\n", errbuf);
        return 1;
    }

    pcap_loop(pcap, -1, handle_packet, NULL);
    pcap_close(pcap);

    return 0;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live("eth0", BUF_SIZE, TRUE, 0, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Error opening capture device: %s\n", errbuf);
        return 1;
    }

    int count = 10;
    capture_packets(handle, count);

    pcap_close(handle);
    return 0;
}