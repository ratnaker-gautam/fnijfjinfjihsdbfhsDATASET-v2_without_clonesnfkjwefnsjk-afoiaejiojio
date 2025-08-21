//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: retro
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_LEN 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct tm *tm;
    char timestr[16];
    int size = header->len;

    // Convert time to local time
    tm = localtime(&header->ts.tv_sec);
    strftime(timestr, sizeof(timestr), "%H:%M:%S", tm);

    // Print packet info
    printf("+--------------------------------------------------------+\n");
    printf("| Packet Capture                                          |\n");
    printf("| Time: %s.%06ld                                      |\n", timestr, header->ts.tv_usec);
    printf("| Packet Size: %d bytes                                 |\n", size);
    printf("+--------------------------------------------------------+\n");
    
    // Print the packet data in hexadecimal format
    printf("Packet Data (Hex): ");
    for (int i = 0; i < size; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Find a suitable device for packet capturing
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Device lookup failed: %s\n", errbuf);
        return 1;
    }

    printf("Using device: %s\n", dev);

    // Open the device for live packet capturing
    handle = pcap_open_live(dev, MAX_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        return 1;
    }

    printf("Starting packet capture...\n");
    
    // Start the packet capturing loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return 0;
}