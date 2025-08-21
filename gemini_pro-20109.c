//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

// Packet structure
typedef struct Packet {
    u_int8_t *data;
    int size;
} Packet;

// Packet handler
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;

    // Extract the packet's payload
    pkt->data = (u_int8_t *)packet;
    pkt->size = header->len;

    // Examine the packet data...
    printf("Elementary, my dear Watson! I've captured a packet:\n");
    for (int i = 0; i < pkt->size; i++) {
        printf("0x%02x ", pkt->data[i]);
    }
    printf("\n\n");
}

int main() {
    char *device = "en0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the network device for packet capture
    if ((handle = pcap_open_live(device, 1500, 1, 1000, errbuf)) == NULL) {
        printf("An error occurred: %s", errbuf);
        return -1;
    }

    // Compile the filter
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp and port 80", 1, 0) == -1) {
        printf("Error compiling the filter: %s", pcap_geterr(handle));
        pcap_close(handle);
        return -1;
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting the filter: %s", pcap_geterr(handle));
        pcap_close(handle);
        return -1;
    }

    // Allocate a packet structure
    Packet pkt;

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, (u_char *)&pkt);

    // Close the device
    pcap_close(handle);

    return 0;
}