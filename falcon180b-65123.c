//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: genious
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <time.h>

#define SNAPLEN 65535
#define MAX_PACKETS 1000

struct packet {
    u_char *data;
    int len;
    struct timeval ts;
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet *p = (struct packet *) args;
    p->data = (u_char *) malloc(header->len);
    p->len = header->len;
    memcpy(p->data, packet, header->len);
    gettimeofday(&p->ts, NULL);
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    struct packet pkts[MAX_PACKETS];
    int num_pkts = 0;
    int i;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device '%s': %s\n", dev, errbuf);
        exit(1);
    }

    pcap_loop(handle, -1, packet_handler, (u_char *) pkts);

    for (i = 0; i < num_pkts; i++) {
        printf("Packet %d:\n", i);
        printf("  Length: %d\n", pkts[i].len);
        printf("  Timestamp: %ld.%06ld\n", pkts[i].ts.tv_sec, pkts[i].ts.tv_usec);
        printf("\n");
    }

    pcap_close(handle);
    return 0;
}