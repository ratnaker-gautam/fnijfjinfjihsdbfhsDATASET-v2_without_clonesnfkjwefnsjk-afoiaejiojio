//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: modular
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Function to print the packet data in a readable format
void print_packet_data(u_char *packet, int len) {
    int i = 0;
    printf("Packet Data:\n");
    for(i = 0; i < len; i++) {
        if(i % 16 == 0) {
            printf("\n");
        }
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

// Function to handle each packet captured
void packet_handler(u_char *packet, const struct pcap_pkthdr *header, void *data) {
    int len = header->caplen;
    print_packet_data(packet, len);
}

// Function to start capturing packets
void start_capture(pcap_t *handle) {
    char errbuf[PCAP_ERRBUF_SIZE];
    if(pcap_loop(handle, -1, packet_handler, NULL) == -1) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }
}

// Function to clean up after capturing packets
void cleanup(pcap_t *handle) {
    if(pcap_dump_flush(handle)!= 0) {
        fprintf(stderr, "Error flushing captured packets: %s\n", pcap_geterr(handle));
        exit(1);
    }
    pcap_close(handle);
}

// Function to capture packets and save them to a file
void capture_packets(const char *interface, const char *filename) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    handle = pcap_open_live(interface, BUFSIZ, 1, 0, errbuf);
    if(handle == NULL) {
        fprintf(stderr, "Error opening interface: %s\n", errbuf);
        exit(1);
    }
    if(pcap_setfilter(handle, "tcp port 80")!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }
    if(pcap_dump_open(handle, filename)!= 0) {
        fprintf(stderr, "Error opening output file: %s\n", pcap_geterr(handle));
        exit(1);
    }
    start_capture(handle);
    cleanup(handle);
}

int main(int argc, char *argv[]) {
    if(argc!= 3) {
        fprintf(stderr, "Usage: %s <interface> <output_file>\n", argv[0]);
        exit(1);
    }
    capture_packets(argv[1], argv[2]);
    return 0;
}