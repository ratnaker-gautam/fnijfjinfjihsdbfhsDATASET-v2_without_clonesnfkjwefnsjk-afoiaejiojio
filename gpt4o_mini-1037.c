//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("\nPacket captured at: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet length: %d bytes\n", header->len);
    
    // Print first 16 bytes of the packet in hexadecimal
    for (int i = 0; i < 16; i++) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 8 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

void start_monitoring(const char *device) {
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        return;
    }

    printf("Monitoring device: %s\n", device);
    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network-device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *device = argv[1];

    start_monitoring(device);

    return EXIT_SUCCESS;
}