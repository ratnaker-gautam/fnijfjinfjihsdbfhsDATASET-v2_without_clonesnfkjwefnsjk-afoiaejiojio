//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

typedef struct {
    u_char *data;
    int len;
} Packet;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *) args;
    pkt->data = (u_char *) malloc(header->len);
    pkt->len = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[50] = "tcp";
    struct bpf_program filter;
    Packet packet;

    handle = pcap_open_live(argv[1], 65535, 0, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening the capture device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, filter_str, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        printf("Error compiling the filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting the filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    packet.data = NULL;
    packet.len = 0;

    while (pcap_loop(handle, -1, process_packet, (u_char *) &packet)!= -1) {
        printf("Received packet with length %d\n", packet.len);
        printf("Data: ");
        for (int i = 0; i < packet.len; i++) {
            printf("%02X ", packet.data[i]);
        }
        printf("\n");
        free(packet.data);
        packet.data = NULL;
        packet.len = 0;
    }

    pcap_close(handle);
    return 0;
}