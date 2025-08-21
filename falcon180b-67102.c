//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pcap.h>

typedef struct {
    u_char *data;
    int len;
} packet_t;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *pkt = (packet_t *) args;
    pkt->data = (u_char *) malloc(header->len);
    pkt->len = header->len;
    memcpy(pkt->data, packet, header->len);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    bpf_u_int32 net, mask;
    char filter_str[] = "tcp and port 80";
    struct bpf_program fp;
    int optimize = 1;
    int netp = 0;
    int code;

    printf("Opening network interface...\n");
    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    printf("Compiling filter expression...\n");
    code = pcap_compile(handle, &fp, filter_str, optimize, netp);
    if (code == -1) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    printf("Setting filter...\n");
    code = pcap_setfilter(handle, &fp);
    if (code == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    printf("Starting packet capture...\n");
    pcap_loop(handle, -1, process_packet, NULL);

    printf("Exiting...\n");
    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}