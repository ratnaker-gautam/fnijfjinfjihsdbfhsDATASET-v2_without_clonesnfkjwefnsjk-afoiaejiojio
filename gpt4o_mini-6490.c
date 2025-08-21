//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cyberpunk
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <errno.h>
#include <time.h>

#define BUFFER_SIZE 65536
#define TIME_FORMAT "%Y-%m-%d %H:%M:%S"

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get current timestamp
    time_t now;
    time(&now);
    struct tm *local = localtime(&now);
    
    char time_buff[20];
    strftime(time_buff, sizeof(time_buff), TIME_FORMAT, local);

    // Print packet info
    printf("\n=========================================\n");
    printf("Captured at: %s\n", time_buff);
    printf("Packet length: %d bytes\n", header->len);
    
    // Print packet data in hexadecimal
    printf("Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
    printf("\n=========================================\n");
}

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];

    // Find a device to capture packets
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    pcap_t *handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Begin packet capturing
    printf("Starting packet capture... Press Ctrl+C to stop.\n");
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}