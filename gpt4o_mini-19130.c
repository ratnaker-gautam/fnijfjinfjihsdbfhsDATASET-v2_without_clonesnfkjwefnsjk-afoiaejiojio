//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: multivariable
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518  // Default max packet size

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet);
void print_hex(const u_char *data, int size);
void print_ascii(const u_char *data, int size);

int main(int argc, char *argv[]) {
    pcap_if_t *interfaces, *temp;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    int packet_count = 0;
    char *dev;

    // Check if any arguments given
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the specified device for packet capture
    dev = argv[1];
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, (u_char *)&packet_count);

    // Close the handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(header, packet);
}

void print_packet_info(const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\nPacket length: %d bytes\n", header->len);
    printf("Captured length: %d bytes\n", header->caplen);
    print_hex(packet, header->len);
    print_ascii(packet, header->len);
}

void print_hex(const u_char *data, int size) {
    printf("Hex Data: ");
    for (int i = 0; i < size; i++) {
        if (i % 16 == 0) printf("\n");
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void print_ascii(const u_char *data, int size) {
    printf("ASCII Data: ");
    for (int i = 0; i < size; i++) {
        if (data[i] >= 32 && data[i] <= 126) {
            printf("%c", data[i]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}