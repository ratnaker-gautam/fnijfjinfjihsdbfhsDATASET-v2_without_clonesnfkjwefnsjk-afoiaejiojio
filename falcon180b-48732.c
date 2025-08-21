//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>

// Define a structure to store packet information
struct packet {
    u_char *data;
    int len;
};

// Define a callback function to process each captured packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet *pkt = (struct packet *) args;
    pkt->data = (u_char *) malloc(header->len);
    memcpy(pkt->data, packet, header->len);
    pkt->len = header->len;
}

// Define a function to print packet information
void print_packet(struct packet *pkt) {
    printf("Packet length: %d\n", pkt->len);
    printf("Packet data: ");
    for (int i = 0; i < pkt->len; i++) {
        printf("%02X ", pkt->data[i]);
    }
    printf("\n");
}

int main() {
    // Open a capture device
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live("eth0", 65535, 0, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening capture device: %s\n", errbuf);
        exit(1);
    }

    // Allocate memory for packet information
    struct packet pkt;
    pkt.data = NULL;
    pkt.len = 0;

    // Set up a callback function to process each captured packet
    pcap_loop(handle, -1, process_packet, (u_char *) &pkt);

    // Close the capture device
    pcap_close(handle);

    // Print packet information
    print_packet(&pkt);

    // Free allocated memory
    free(pkt.data);

    return 0;
}