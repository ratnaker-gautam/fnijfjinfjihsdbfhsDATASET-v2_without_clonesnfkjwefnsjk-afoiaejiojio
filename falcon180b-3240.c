//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <pcap.h>

#define MAX_SNAPLEN 65535
#define MAX_PKT_NUM 1000

typedef struct {
    u_char *data;
    size_t size;
} packet_t;

packet_t *packets = NULL;
int packet_count = 0;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) malloc(sizeof(packet_t));
    if (pkt == NULL) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }

    pkt->data = (u_char *) malloc(header->caplen);
    if (pkt->data == NULL) {
        printf("Error: Failed to allocate memory.\n");
        free(pkt);
        exit(1);
    }

    memcpy(pkt->data, packet, header->caplen);
    pkt->size = header->caplen;

    packets = realloc(packets, sizeof(packet_t) * ++packet_count);
    if (packets == NULL) {
        printf("Error: Failed to allocate memory.\n");
        free(pkt->data);
        free(pkt);
        exit(1);
    }

    packets[packet_count - 1] = *pkt;
}

void print_packets() {
    for (int i = 0; i < packet_count; i++) {
        printf("Packet %d:\n", i + 1);
        for (int j = 0; j < packets[i].size; j++) {
            printf("%02X ", packets[i].data[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    const u_char *packet;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(argv[1], MAX_SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);

    print_packets();

    return 0;
}