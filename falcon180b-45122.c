//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

#define BUF_SIZE 65535
#define SNAP_LEN 65535

/* Function to print the packet details */
void print_packet_details(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Size: %d\n", header->len);
    printf("Packet Data:\n");
    int i;
    for (i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

/* Function to handle packets */
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_details(args, header, packet);
}

int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    /* Get the device name */
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(1);
    }
    dev = argv[1];

    /* Open the device for capturing */
    handle = pcap_open_live(dev, BUF_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    /* Compile the filter */
    if (pcap_compile(handle, &filter, "tcp", 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter\n");
        exit(1);
    }

    /* Set the filter */
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter\n");
        exit(1);
    }

    /* Start capturing packets */
    if (pcap_loop(handle, -1, handle_packet, NULL)!= 0) {
        fprintf(stderr, "Error capturing packets\n");
        exit(1);
    }

    /* Close the device */
    pcap_close(handle);

    return 0;
}