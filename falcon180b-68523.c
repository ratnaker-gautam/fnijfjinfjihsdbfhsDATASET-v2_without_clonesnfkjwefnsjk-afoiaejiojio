//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_CAPTURE_SIZE 65535
#define MAX_NUM_PACKETS 1000

struct packet_info {
    u_char *data;
    int size;
    struct timeval timestamp;
};

struct packet_info packets[MAX_NUM_PACKETS];
int num_packets = 0;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *pkt = &packets[num_packets];
    pkt->data = (u_char *) malloc(header->len);
    memcpy(pkt->data, packet, header->len);
    pkt->size = header->len;
    gettimeofday(&pkt->timestamp, NULL);
    num_packets++;
}

void print_packets() {
    for (int i = 0; i < num_packets; i++) {
        struct packet_info *pkt = &packets[i];
        printf("Packet %d: ", i);
        for (int j = 0; j < pkt->size; j++) {
            printf("%02X ", pkt->data[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);

    print_packets();

    return 0;
}