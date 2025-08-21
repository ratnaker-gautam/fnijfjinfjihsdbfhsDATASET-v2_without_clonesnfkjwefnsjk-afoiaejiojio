//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <errno.h>
#include <string.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 1514
#define BUFSIZE 1024

typedef struct {
    u_char *data;
    int size;
} packet_t;

packet_t *packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)packet;
    struct tcphdr *tcp_header = (struct tcphdr *) (packet + ip_header->ihl * 4);

    if (ip_header->protocol == IPPROTO_TCP) {
        if (tcp_header->syn == 1 && tcp_header->ack == 0) {
            printf("SYN packet detected\n");
        } else if (tcp_header->fin == 1 || tcp_header->rst == 1) {
            printf("Connection terminated\n");
        }
    }
}

void loop(pcap_t *handle, int cnt) {
    const u_char *packet;
    struct pcap_pkthdr header;

    while (cnt-- > 0) {
        packet = pcap_next(handle, &header);
        if (packet!= NULL) {
            process_packet(packet, &header, packet);
        }
    }
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev;
    int cnt;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, loop, NULL);

    pcap_close(handle);

    return 0;
}