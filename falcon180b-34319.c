//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int size;
} Packet;

pcap_t *handle;
char *dev = "eth0";
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet *pkt = (Packet *) args;
    pkt->data = (u_char *) malloc(header->len);
    if (pkt->data == NULL) {
        printf("Error: Failed to allocate memory for packet data.\n");
        exit(1);
    }
    memcpy(pkt->data, packet, header->len);
    pkt->size = header->len;
}

int main() {
    char filter_exp[] = "ip";
    bpf_u_int32 netp, maskp;
    bpf_u_int32 *net = &netp;
    bpf_u_int32 *mask = &maskp;
    struct bpf_program fp;
    int optimize = 0;
    int ret;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 1, net)!= 0) {
        printf("Error: Failed to compile filter expression.\n");
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        printf("Error: Failed to set filter.\n");
        exit(1);
    }

    while (TRUE) {
        ret = pcap_loop(handle, -1, process_packet, NULL);
        if (ret == -1) {
            printf("Error: %s\n", pcap_geterr(handle));
            exit(1);
        }
    }

    return 0;
}