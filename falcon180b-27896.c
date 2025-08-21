//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <errno.h>
#include <string.h>

#define MAX_PKT_LEN 65535
#define SNAPLEN 65535
#define PROMISC 1
#define TRUE 1
#define FALSE 0

pcap_t *handle;
char *dev = NULL;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet length: %d\n", header->len);
    printf("Packet data:\n");
    for(int i=0; i<header->len; i++){
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if(argc!= 3){
        printf("Usage: %s <interface> <pcap_file>\n", argv[0]);
        return 1;
    }

    dev = argv[1];
    char *pcap_file = argv[2];

    handle = pcap_open_live(dev, SNAPLEN, PROMISC, 0, errbuf);

    if(handle == NULL){
        printf("Error: %s\n", errbuf);
        return 1;
    }

    pcap_dump_open(handle, pcap_file);

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_dump_close(handle);
    pcap_close(handle);

    return 0;
}