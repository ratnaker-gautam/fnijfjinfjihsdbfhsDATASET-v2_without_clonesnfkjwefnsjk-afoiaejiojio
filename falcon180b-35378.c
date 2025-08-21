//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define MAX_PKT_COUNT 1000

typedef struct {
    u_char *data;
    u_int size;
} Packet;

Packet *packets = NULL;
int packet_count = 0;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    if (packet_count >= MAX_PKT_COUNT) {
        printf("Reached maximum packet count. Exiting...\n");
        exit(0);
    }

    Packet *new_packet = malloc(sizeof(Packet));
    if (!new_packet) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    new_packet->data = malloc(header->caplen);
    if (!new_packet->data) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    memcpy(new_packet->data, packet, header->caplen);
    new_packet->size = header->caplen;

    packets = realloc(packets, sizeof(Packet) * ++packet_count);
    packets[packet_count - 1] = *new_packet;
}

void print_packets() {
    for (int i = 0; i < packet_count; i++) {
        printf("Packet %d:\n", i + 1);
        printf("Size: %d bytes\n", packets[i].size);
        printf("Data: ");
        for (int j = 0; j < packets[i].size; j++) {
            printf("%02X ", packets[i].data[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle = pcap_open_live(dev, MAX_PKT_SIZE, 1, 0, errbuf);
    if (!handle) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);

    print_packets();

    return 0;
}