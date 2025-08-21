//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: introspective
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <arpa/inet.h>

// Packet handler function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Extract timestamp
    time_t now = header->ts.tv_sec;
    char ts[64];
    struct tm *tm_info = localtime(&now);
    strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Print timestamp and packet length
    printf("Time: %s.%06ld, Length: %d bytes\n", ts, header->ts.tv_usec, header->len);
    
    // Print first 16 bytes of the packet in HEX
    printf("Packet Data: ");
    for(int i = 0; i < 16 && i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    char *dev; // Device to capture packets from
    char error_buffer[PCAP_ERRBUF_SIZE]; // Buffer to hold error messages
    pcap_t *handle; // Handle for the packet capture

    // Check command-line arguments to ensure a device is specified
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];
    
    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, error_buffer);
        return EXIT_FAILURE;
    }

    // Set a filter to capture only TCP packets (optional)
    struct bpf_program fp;
    char filter_exp[] = "tcp"; // Filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    
    pcap_freecode(&fp); // Free the compiled filter

    printf("Capture started on %s...\n", dev);
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Close the pcap handle
    pcap_close(handle);

    return EXIT_SUCCESS;
}