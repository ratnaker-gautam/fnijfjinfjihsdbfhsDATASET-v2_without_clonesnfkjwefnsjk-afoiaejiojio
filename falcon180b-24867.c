//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

typedef struct {
    u_char *data;
    size_t size;
} packet_t;

void die(const char *s) {
    perror(s);
    exit(1);
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *)args;
    pkt->data = malloc(header->caplen);
    if (pkt->data == NULL) {
        die("malloc");
    }
    memcpy(pkt->data, packet, header->caplen);
    pkt->size = header->caplen;
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_expr[100] = "tcp port 80";
    struct bpf_program fp;
    int net = 1, mask = 0xff000000, ret = 0;
    char *dev = argv[1];
    packet_t pkt;

    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        die(errbuf);
    }

    if (pcap_compile(handle, &fp, filter_expr, 0, mask)!= 0) {
        die("pcap_compile");
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        die("pcap_setfilter");
    }

    pkt.data = NULL;
    pkt.size = 0;

    while ((ret = pcap_loop(handle, -1, process_packet, (u_char *)&pkt)) >= 0) {
        if (ret == -1) {
            die("pcap_loop");
        }

        if (ret == 0) {
            continue;
        }

        if (pkt.data!= NULL) {
            printf("Received packet: %d bytes\n", pkt.size);
            printf("Packet data: %s\n", pkt.data);
            free(pkt.data);
            pkt.data = NULL;
            pkt.size = 0;
        }
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}