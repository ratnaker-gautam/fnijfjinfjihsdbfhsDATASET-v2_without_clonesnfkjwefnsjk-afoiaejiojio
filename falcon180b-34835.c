//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: safe
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define MAX_NUM_PACKETS 1000

void print_packet_info(pcap_t *handle, const u_char *packet, int length) {
    const u_char *data = packet;
    printf("Packet Length: %d\n", length);
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr*)data));
    data += sizeof(struct in_addr);
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr*)data));
    data += sizeof(struct in_addr);
    printf("Protocol: %d\n", *(data));
    printf("Payload:\n");
    for (int i = 0; i < length - 4; i++) {
        printf("%02X ", *(data + i));
        if (i % 16 == 15) {
            printf("\n");
        }
    }
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(args, packet, header->len);
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    int count = 0;

    handle = pcap_open_live(dev, BUFSIZ, 0, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    printf("Press Ctrl+C to stop capturing\n");
    while (count < MAX_NUM_PACKETS) {
        pcap_loop(handle, -1, process_packet, NULL);
        count++;
    }

    pcap_close(handle);
    return 0;
}