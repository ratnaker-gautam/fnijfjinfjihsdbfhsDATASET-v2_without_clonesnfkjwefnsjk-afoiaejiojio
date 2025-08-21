//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>
#include <time.h>

#define MAX_PACKET_SIZE 65536
#define MAX_NUM_PACKETS 10000

typedef struct {
    time_t timestamp;
    unsigned char *data;
    int size;
} Packet;

void print_packet(const u_char *packet, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *)args;
    pkt->timestamp = header->ts.tv_sec;
    pkt->data = (unsigned char *)malloc(header->caplen);
    memcpy(pkt->data, packet, header->caplen);
    pkt->size = header->caplen;
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    Packet packets[MAX_NUM_PACKETS];
    int num_packets = 0;
    int max_packets = 10;
    int i;

    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, (u_char *)packets);

    for (i = 0; i < num_packets; i++) {
        printf("Timestamp: %ld\n", packets[i].timestamp);
        printf("Size: %d\n", packets[i].size);
        print_packet(packets[i].data, packets[i].size);
        free(packets[i].data);
    }

    pcap_close(handle);
    return 0;
}