//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: shocked
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netdb.h>

char *dev;
pcap_t *handle;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    int len = header->caplen;
    const u_char *data = packet;

    printf("Received packet of length %d\n", len);

    if (header->len > 1500) {
        printf("This is a large packet\n");
    }

    if (data[0] == 0x45 && data[1] == 0x00) {
        printf("This is an Ethernet packet\n");
    }

    if (data[0] == 0x08 && data[1] == 0x00) {
        printf("This is an IP packet\n");
    }

    if (data[0] == 0x06 && data[1] == 0x00) {
        printf("This is a TCP packet\n");
    }

    if (data[0] == 0x11 && data[1] == 0x00) {
        printf("This is a UDP packet\n");
    }

    if (data[0] == 0x08 && data[1] == 0x06) {
        printf("This is an ARP packet\n");
    }

    if (data[0] == 0x08 && data[1] == 0x00 && data[2] == 0x27 && data[3] == 0x00) {
        printf("This is an ICMP packet\n");
    }
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    int net = 0;
    int protocol = 0;
    int snaplen = 65535;
    int promisc = 0;
    int to_ms = 1000;

    dev = "eth0";

    handle = pcap_open_live(dev, snaplen, promisc, to_ms, errbuf);

    if (handle == NULL) {
        printf("Error while opening device: %s\n", errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, got_packet, NULL);

    pcap_close(handle);

    return 0;
}