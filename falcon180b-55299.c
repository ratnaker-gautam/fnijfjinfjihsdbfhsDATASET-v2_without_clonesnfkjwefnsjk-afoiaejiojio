//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: retro
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define SNAPLEN 65535

/* Callback function to process each packet */
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received:\n");
    printf("Size: %d\n", header->len);
    printf("Data: ");
    for(int i=0; i<header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    /* Open device for capturing */
    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if(handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        return 1;
    }

    /* Compile filter */
    if(pcap_compile(handle, &filter, "tcp or udp", 0, 0)!= 0) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    /* Set filter */
    if(pcap_setfilter(handle, &filter)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    /* Loop to capture packets */
    while(1) {
        char packet[MAX_PACKET_SIZE];
        struct pcap_pkthdr header;
        int res = pcap_next_ex(handle, &header, packet);

        if(res == -1) {
            printf("Error capturing packet: %s\n", pcap_geterr(handle));
            return 1;
        } else if(res == 0) {
            printf("No more packets available\n");
            break;
        } else {
            /* Process packet */
            packet_handler(NULL, &header, packet);
        }
    }

    /* Close device */
    pcap_close(handle);
    return 0;
}