//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/icmp6.h>
#include <time.h>

#define MAX_PACKET_SIZE 65535
#define MAX_PACKET_COUNT 1000

struct packet_info {
    time_t timestamp;
    int packet_count;
};

void print_packet_info(struct packet_info *packet_info) {
    printf("Packet count: %d\n", packet_info->packet_count);
}

void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *packet_info = user;
    packet_info->packet_count++;
    packet_info->timestamp = time(NULL);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        return 1;
    }

    struct packet_info packet_info = {0};
    pcap_loop(handle, -1, packet_handler, &packet_info);

    pcap_close(handle);

    return 0;
}