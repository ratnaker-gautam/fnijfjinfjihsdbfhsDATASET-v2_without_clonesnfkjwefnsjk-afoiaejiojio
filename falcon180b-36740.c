//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>

#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

void DisplayPacket(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("-----------------------------\n");
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    char filter_exp[] = "tcp and port 80";
    struct bpf_program fp;
    int optimize = 1;
    int netmask = 0xFFFFFFFF;

    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, netmask)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, DisplayPacket, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}