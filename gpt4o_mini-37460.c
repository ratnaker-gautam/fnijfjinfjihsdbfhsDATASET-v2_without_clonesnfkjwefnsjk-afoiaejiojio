//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define ERROR_BUFFER_SIZE 256

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured at %s", ctime((const time_t*)&header->ts.tv_sec));
    printf("Packet length: %d bytes\n", header->len);
    
    // Print the first 16 bytes of the packet
    for (int i = 0; i < 16; i++) {
        printf("%02x ", packet[i]);
        if (i == 7) printf(" ");
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    char *device;                 // Device to capture packets from
    char error_buffer[ERROR_BUFFER_SIZE]; // Error buffer
    pcap_t *handle;              // Packet capture handle
    struct bpf_program fp;       // Compiled filter program
    char filter_exp[] = "ip";    // Filter expression
    bpf_u_int32 net;             // Network address
    bpf_u_int32 mask;            // Network mask

    // Check if device name is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    device = argv[1];

    // Get the network address and mask for the device
    if (pcap_lookupnet(device, &net, &mask, error_buffer) == -1) {
        fprintf(stderr, "Error getting netmask for device %s: %s\n", device, error_buffer);
        net = 0;
        mask = 0;
    }

    // Open the device for packet capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        exit(EXIT_FAILURE);
    }

    // Compile the filter expression into a program
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Set the compiled filter program
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Free the compiled filter
    pcap_freecode(&fp);

    // Start capturing packets
    printf("Capturing packets on device %s...\n", device);
    pcap_loop(handle, 10, packet_handler, NULL); // Capture 10 packets

    // Cleanup
    pcap_close(handle);
    printf("Capture complete. Exiting program...\n");

    return 0;
}