//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <ctype.h>

#define MAX_DATA_SIZE 65536
#define MAX_PACKETS 1000

typedef struct packet {
    u_char *data;
    int size;
    struct packet *next;
} packet_t;

packet_t *packets = NULL;
int packet_count = 0;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *packet_ptr = (packet_t *) malloc(sizeof(packet_t));
    packet_ptr->data = (u_char *) malloc(header->caplen);
    packet_ptr->size = header->caplen;
    memcpy(packet_ptr->data, packet, header->caplen);
    packet_ptr->next = NULL;

    if (packets == NULL) {
        packets = packet_ptr;
    } else {
        packet_t *last_packet = packets;
        while (last_packet->next!= NULL) {
            last_packet = last_packet->next;
        }
        last_packet->next = packet_ptr;
    }

    packet_count++;

    if (packet_count == MAX_PACKETS) {
        printf("Max packet limit reached.\n");
        exit(1);
    }
}

void print_packets() {
    packet_t *packet_ptr = packets;
    while (packet_ptr!= NULL) {
        printf("Packet %d:\n", packet_count);
        int i = 0;
        while (i < packet_ptr->size) {
            printf("%02X ", packet_ptr->data[i]);
            i++;
            if (i % 16 == 0) {
                printf("\n");
            }
        }
        printf("\n");
        packet_ptr = packet_ptr->next;
    }
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(argv[1], 65535, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);

    print_packets();

    return 0;
}