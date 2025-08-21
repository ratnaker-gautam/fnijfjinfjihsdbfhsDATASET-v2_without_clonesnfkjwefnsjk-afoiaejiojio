//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PKT_SIZE 65535

struct packet {
    char data[MAX_PKT_SIZE];
    int size;
};

void process_packet(u_char* args, const struct pcap_pkthdr* header, const u_char* packet) {
    struct packet pkt;
    memcpy(pkt.data, packet, header->caplen);
    pkt.size = header->caplen;
    printf("Packet size: %d\n", pkt.size);
    printf("Packet data: %s\n", pkt.data);
}

int main(int argc, char* argv[]) {
    char* device = "eth0";
    char* filter = "tcp";
    pcap_t* handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    struct bpf_program fp;

    /* Open device for capturing */
    handle = pcap_open_live(device, MAX_PKT_SIZE, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    /* Compile filter expression */
    if (pcap_compile(handle, &fp, filter, 0, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* Set filter */
    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* Start capturing packets */
    pcap_loop(handle, -1, process_packet, NULL);

    /* Close device */
    pcap_close(handle);

    return 0;
}