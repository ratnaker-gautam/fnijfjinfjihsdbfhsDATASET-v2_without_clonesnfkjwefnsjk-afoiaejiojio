//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: single-threaded
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

// Function to print the data in a packet
void print_packet(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes) {
    printf("Timestamp: %ld.%06d\n", h->ts.tv_sec, h->ts.tv_usec);
    printf("Length: %d\n", h->len);
    printf("Data: ");
    for (int i = 0; i < h->len; i++) {
        printf("%02x", bytes[i]);
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    // Check if the user provided a device name
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Create a filter to capture all packets
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp", 1, 0) < 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the filter on the device
    if (pcap_setfilter(handle, &filter) < 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start a loop to capture packets
    pcap_loop(handle, -1, print_packet, NULL);

    // Close the device
    pcap_close(handle);

    return EXIT_SUCCESS;
}