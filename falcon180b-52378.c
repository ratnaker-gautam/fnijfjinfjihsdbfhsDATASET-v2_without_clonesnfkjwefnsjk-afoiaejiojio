//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>

// Define the maximum length of a packet
#define MAX_PACKET_LEN 65536

// Define the callback function for processing packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received: %d bytes\n", header->len);
}

// Main function
int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = NULL;
    struct bpf_program filter;
    int net = 0;
    int mask = 0;
    int ret = 0;

    // Check if the correct number of arguments are provided
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <device> <filter>\n", argv[0]);
        exit(1);
    }

    // Open the network device
    dev = argv[1];
    handle = pcap_open_live(dev, MAX_PACKET_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    ret = pcap_compile(handle, &filter, argv[2], 0, net);
    if (ret == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    ret = pcap_setfilter(handle, &filter);
    if (ret == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    ret = pcap_loop(handle, -1, packet_handler, NULL);
    if (ret == -1) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Close the network device
    pcap_close(handle);
    exit(0);
}