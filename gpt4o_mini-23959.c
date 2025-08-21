//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <string.h>

#define SNAP_LEN 65535  // Capture packets up to this byte length
#define PROMISC_MODE 1  // Set to 1 for promiscuous mode
#define TIMEOUT 1000    // Timeout in milliseconds

// Callback function to process each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\nPacket captured at timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
    printf("Packet length: %d bytes\n", header->len);
    
    // Print the first 64 bytes of the packet in hex format
    for (int i = 0; i < 64 && i < header->len; ++i) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    if (header->len > 64) {
        printf("...\n");
    }
}

int main(int argc, char *argv[]) {
    char *dev;                // Network device to capture from
    char errbuf[PCAP_ERRBUF_SIZE];  // Buffer to hold error messages
    pcap_t *handle;          // Packet capture handle

    // Check for the correct number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Network device name
    dev = argv[1];

    // Open the capture interface
    handle = pcap_open_live(dev, SNAP_LEN, PROMISC_MODE, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter to capture TCP packets only (optional)
    struct bpf_program filter; // Holds the compiled filter
    const char *filter_exp = "tcp"; // Filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL); // 0 means indefinite loop

    // Cleanup
    pcap_freecode(&filter);
    pcap_close(handle);
    
    return EXIT_SUCCESS;
}