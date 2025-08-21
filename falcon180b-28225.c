//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define BUF_SIZE 1024
#define SNAP_LEN 1514

// Function to process the packet
void process_packet(u_char* args, const struct pcap_pkthdr* pkthdr, const u_char* packet) {
    printf("Received packet with length %d\n", pkthdr->len);
}

int main(int argc, char* argv[]) {
    char* dev = "eth0"; // Device name to capture packets
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer to store error messages
    pcap_t* handle = NULL; // Handle to the packet capture session
    char filter_exp[100] = "tcp port 80"; // Filter expression to capture only HTTP packets
    bpf_u_int32 netmask, subnet_mask;
    bpf_u_int32 ip;
    bpf_u_int32 mask;
    struct bpf_program filter;
    int opt = 1;

    // Set the device name and filter expression
    if (pcap_lookupnet(dev, &netmask, &subnet_mask, errbuf) == -1) {
        fprintf(stderr, "Error looking up network interface: %s\n", errbuf);
        exit(1);
    }

    // Set the filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, netmask)!= 0) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the packet capture options
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start the packet capture session
    if (pcap_loop(handle, -1, process_packet, NULL)!= 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    return 0;
}