//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received!\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_string[100];
    struct bpf_program fp;
    int optimize = 1;
    int net = 0;
    int mask = 0;
    int ret = 0;
    int count = 0;

    if (pcap_lookupnet("eth0", &net, &mask, errbuf) == -1) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    sprintf(filter_string, "tcp or udp");

    if ((handle = pcap_open_live("eth0", SNAPLEN, 1, 1000, errbuf)) == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_string, 0, net)!= 0) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (TRUE) {
        ret = pcap_loop(handle, 0, got_packet, NULL);

        if (ret == -1) {
            printf("Error: %s\n", pcap_geterr(handle));
            exit(1);
        }

        if (ret == -2) {
            printf("Error: %s\n", pcap_geterr(handle));
            exit(1);
        }

        if (ret == -3) {
            printf("Error: %s\n", pcap_geterr(handle));
            exit(1);
        }

        if (ret > 0) {
            count++;
        }
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    printf("Received %d packets\n", count);

    return 0;
}