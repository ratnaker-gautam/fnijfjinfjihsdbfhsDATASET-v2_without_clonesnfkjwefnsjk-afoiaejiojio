//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cyberpunk
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <arpa/inet.h>

#define MAX_PKT_SIZE 65536

typedef struct {
    uint8_t *data;
    size_t size;
} Packet;

void process_packet(const struct pcap_pkthdr *header, const uint8_t *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

void packet_handler(u_char *user, const struct pcap_pkthdr *header, const uint8_t *packet) {
    Packet packet_data;
    packet_data.data = (uint8_t *)malloc(header->len);
    packet_data.size = header->len;
    memcpy(packet_data.data, packet, header->len);

    process_packet(header, packet_data.data);

    free(packet_data.data);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev = "eth0";
    pcap_t *handle;
    handle = pcap_open_live(dev, BUFSIZ, 0, 1000, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_close(handle);
    return 0;
}