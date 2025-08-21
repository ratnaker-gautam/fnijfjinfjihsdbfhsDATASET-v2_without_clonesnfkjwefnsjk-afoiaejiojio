//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535

// Function to print the details of each packet
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle the captured packets
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received a packet of size %d\n", header->len);
    // Do something with the packet data
}

// Main function to start the packet capture
int main(int argc, char **argv) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    // Open the device for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    // Compile and set the filter
    fp.bf_insns = "ip";
    if (pcap_compile(handle, &fp, "ip", 0, PCAP_NETMASK_UNKNOWN)!= 0) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start the packet capture
    pcap_loop(handle, -1, handle_packet, NULL);

    // Close the device
    pcap_close(handle);

    return 0;
}