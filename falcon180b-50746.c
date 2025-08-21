//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} Packet;

typedef struct {
    Packet *packet;
    struct pcap_pkthdr header;
} PacketInfo;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet with size %d\n", header->len);
}

void cleanup(void) {
    printf("Cleaning up...\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev = "eth0";
    pcap_t *handle;
    int res;

    printf("Starting packet capture...\n");

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening capture device: %s\n", errbuf);
        return 1;
    }

    res = pcap_setfilter(handle, "tcp");
    if (res!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_freecode(&res);
    pcap_close(handle);

    return 0;
}