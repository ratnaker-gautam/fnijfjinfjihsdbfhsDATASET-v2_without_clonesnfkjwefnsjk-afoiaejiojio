//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: recursive
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_CAPTURE_LENGTH 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void start_capture(const char *dev);

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *dev = argv[1];
    start_capture(dev);
    
    return EXIT_SUCCESS;
}

void start_capture(const char *dev) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for live capture
    handle = pcap_open_live(dev, MAX_CAPTURE_LENGTH, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start the packet processing loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    static int packet_count = 0;

    // Increment packet count
    packet_count++;

    // Print packet information
    printf("Packet Number: %d\n", packet_count);
    printf("Length: %d bytes\n", header->len);
    printf("Captured Length: %d bytes\n", header->caplen);

    // Print timestamp
    struct tm *tm_info;
    char time_string[20];
    tm_info = localtime((const time_t *)&header->ts.tv_sec);
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("Timestamp: %s.%06ld\n", time_string, header->ts.tv_usec);

    // Call start_capture recursively (ignore args for simplicity)
    start_capture(pcap_lookupdev(NULL)); // Look up the next available device

    // Optional: add conditional exit to prevent endless recursion
    if (packet_count >= 10) { // Limit the number of packets processed
        exit(0);
    }
}