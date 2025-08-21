//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAXBYTES2CAPTURE 2048

void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Header information
    printf("Packet capture length: %d\n", header->len);
    printf("Packet total length: %d\n", header->caplen);
    
    // Looping through bytes
    printf("Packet data:\n");
    for (int i = 0; i < header->caplen; i++) {
        if (i % 16 == 0) {
            printf("\n%04x  ", i);
        }
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

void printUsage() {
    printf("Use: ./packet_monitor <interface>\n");
    printf("Example: ./packet_monitor eth0\n");
}

int main(int argc, char *argv[]) {
    // The zigzagging decision tree begins
    if (argc != 2) {
        printUsage();
        return EXIT_FAILURE;
    }
    
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // The snare of the pcap
    pcap_t *handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // The key to the observation
    pcap_loop(handle, 0, packetHandler, NULL);
    
    // The end of the line
    pcap_close(handle);
    return EXIT_SUCCESS;
}