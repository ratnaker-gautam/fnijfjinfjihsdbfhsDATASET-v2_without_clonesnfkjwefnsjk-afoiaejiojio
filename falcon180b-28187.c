//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Donald Knuth
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open the device for capturing
    handle = pcap_open_live(dev, BUF_SIZE, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    // Compile and set the filter
    if (pcap_compile(handle, &filter, "tcp", 0, PCAP_NETMASK_UNKNOWN) == -1) {
        printf("Error: Failed to set filter\n");
        exit(1);
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error: Failed to set filter\n");
        exit(1);
    }

    // Start capturing the packets
    pcap_loop(handle, -1, print_packet, NULL);

    // Close the capture device
    pcap_close(handle);

    return 0;
}