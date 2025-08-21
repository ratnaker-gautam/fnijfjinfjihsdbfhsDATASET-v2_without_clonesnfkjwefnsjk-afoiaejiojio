//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65535
#define ETHHDR_SIZE 14
#define IPV4_HDR_SIZE 20

void process_packet(const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const u_char *packet, int size);
void print_tcp_info(const u_char *packet);
void print_ip_info(const u_char *packet);

int main(int argc, char *argv[]) {
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Monitoring packets on device: %s\n", dev);

    pcap_loop(handle, 0, process_packet, NULL);

    pcap_close(handle);
    return EXIT_SUCCESS;
}

void process_packet(const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(packet, header->len);
}

void print_packet_info(const u_char *packet, int size) {
    printf("\nPacket Capture Length: %d\n", size);
    printf("Ethernet Header:\n");

    // Print Ethernet Header
    for (int i = 0; i < ETHHDR_SIZE; i++) {
        printf("%02x ", packet[i]);
        if (i == 5) printf(" -> ");
        if (i == 11) printf("\n");
    }
    printf("\n");

    // Check for IPv4
    if (packet[ETHHDR_SIZE] >> 4 == 4) {
        print_ip_info(packet + ETHHDR_SIZE);
    }
}

void print_ip_info(const u_char *packet) {
    printf("IPv4 Header:\n");

    printf("Source IP: %d.%d.%d.%d\n",
        packet[12], packet[13], packet[14], packet[15]);
    printf("Destination IP: %d.%d.%d.%d\n",
        packet[16], packet[17], packet[18], packet[19]);

    // Check for TCP
    if (packet[9] == 6) {
        print_tcp_info(packet + IPV4_HDR_SIZE + ETHHDR_SIZE);
    }
}

void print_tcp_info(const u_char *packet) {
    printf("TCP Header:\n");
    printf("Source Port: %d\n", (packet[0] << 8) + packet[1]);
    printf("Destination Port: %d\n", (packet[2] << 8) + packet[3]);
    printf("Seq Number: %u\n", ((packet[4] << 24) + (packet[5] << 16) + 
                                 (packet[6] << 8) + packet[7]));
    printf("Ack Number: %u\n", ((packet[8] << 24) + (packet[9] << 16) + 
                                 (packet[10] << 8) + packet[11]));
    printf("Flags: %02x\n", packet[13]);

    printf("\n-----------------------------------\n");
}